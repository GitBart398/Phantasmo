#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cuda_runtime.h>
#include <cooperative_groups.h>
#include <limits>
#include <bits/stdc++.h>
using namespace std;

namespace cg = cooperative_groups;

#define DIM 256
#define N_ELEMENTS (DIM * DIM * DIM) // 16,777,216 elementen (~134.22 MB per array)
#define BLOCK_SIZE 256

template <typename T>
void cpu_fwht(std::vector<T>& a) {
    const size_t n = 256*256*256;
    for (size_t h = 1; h < n; h <<= 1) {
        for (size_t i = 0; i < n; i += h << 1) {
            for (size_t j = i; j < i + h; ++j) {
                T x = a[j], y = a[j | h];
                a[j] = x + y;
                a[j | h] = x - y;
            }
        }
    }
}

// --- KERNEL 1: In-place FWHT voor A en B (Grid-Stride) ---
__global__ void fwhtInPlaceKernel(double* d_data, int num_blocks_launched) {
    cg::grid_group grid = cg::this_grid();

    for (long long len = 1; len < N_ELEMENTS; len <<= 1) {
        long long base_tid = (long long)blockIdx.x * blockDim.x + threadIdx.x;
        long long stride = (long long)num_blocks_launched * blockDim.x;

        for (long long tid = base_tid; tid < N_ELEMENTS; tid += stride) {
            if ((tid & len) == 0) {
                double u = d_data[tid];
                double v = d_data[tid + len];
                d_data[tid]       = u + v;
                d_data[tid + len] = u - v;
            }
        }
        grid.sync(); 
    }
}

// --- KERNEL 2: 4-Way Pointwise Multiply, Final FWHT, and Max (VRAM Pointer Shifting) ---
__global__ void multiply4WayAndFinalFwhtKernel(const double* d_A_fwht, 
                                               const double* d_B_fwht, 
                                               const double* d_C_fwht,
                                               const double* d_K_split_collection, 
                                               double* d_out_workspace, 
                                               double* d_globalMax, 
                                               int k_local_index, 
                                               int num_blocks_launched) {
    cg::grid_group grid = cg::this_grid();
    
    // Herstelde shared memory declaratie om parser-fouten te voorkomen
    __shared__ double s_data[BLOCK_SIZE]; 

    long long base_tid = (long long)blockIdx.x * blockDim.x + threadIdx.x;
    long long stride = (long long)num_blocks_launched * blockDim.x;
    int thread_idx = threadIdx.x; 

    long long k_offset = (long long)k_local_index * N_ELEMENTS;
    double thread_max = -1e30;

    for (long long block_offset = base_tid - thread_idx; block_offset < N_ELEMENTS; block_offset += stride) {
        long long tid = block_offset + thread_idx;
        if (tid >= N_ELEMENTS) break;

        s_data[thread_idx] = d_A_fwht[tid] * d_B_fwht[tid] * d_C_fwht[tid] * d_K_split_collection[k_offset + tid];
        __syncthreads(); 

        #pragma unroll
        for (int len = 1; len < BLOCK_SIZE; len <<= 1) {
            if ((thread_idx & len) == 0) {
                double u = s_data[thread_idx];
                double v = s_data[thread_idx + len];
                s_data[thread_idx]       = u + v;
                s_data[thread_idx + len] = u - v;
            }
            __syncthreads(); 
        }
        d_out_workspace[tid] = s_data[thread_idx];
    }
    grid.sync(); 

    for (long long len = 256; len < N_ELEMENTS; len <<= 1) {
        for (long long tid = base_tid; tid < N_ELEMENTS; tid += stride) {
            if ((tid & len) == 0) {
                double u = d_out_workspace[tid];
                double v = d_out_workspace[tid + len];
                d_out_workspace[tid]       = u + v;
                d_out_workspace[tid + len] = u - v;
            }
        }
        grid.sync(); 
    }

    for (long long tid = base_tid; tid < N_ELEMENTS; tid += stride) {
        if (d_out_workspace[tid] > thread_max) {
            thread_max = d_out_workspace[tid];
        }
    }

    double local_max = thread_max;
    for (int offset = 16; offset > 0; offset /= 2) {
        double remote_val = __shfl_down_sync(0xffffffff, local_max, offset);
        if (remote_val > local_max) local_max = remote_val;
    }

    if ((base_tid % 32) == 0) {
        unsigned long long* address_as_ull = (unsigned long long*)d_globalMax;
        unsigned long long old = *address_as_ull, assumed;
        do {
            assumed = old;
            double old_val = __longlong_as_double(assumed);
            double new_val = max(old_val, local_max);
            old = atomicCAS(address_as_ull, assumed, __double_as_longlong(new_val));
        } while (assumed != old);
    }
}

// C++ Helper function that takes care of the loops
void runLoopsForKBatch(int in4_start, int in4_end, 
                       const double* h_fwht_in4_precompute, double* d_fwht_in4_precompute,
                       const vector<double>& h_in1, vector<double>& h_in2, vector<double>& h_in3,
                       double* d_in1, double* d_in2, double* d_in3, double* d_out_workspace, double* d_globalMax,
                       int total_blocks_A, int total_blocks_Final, int threadsPerBlock, size_t array_bytes, const int next_in2, const int in1) {

    byte s_box[256] = {std::byte{0x63}, std::byte{0x7c}, std::byte{0x77}, std::byte{0x7b}, std::byte{0xf2}, std::byte{0x6b}, std::byte{0x6f}, std::byte{0xc5}, std::byte{0x30}, std::byte{0x01}, std::byte{0x67}, std::byte{0x2b}, std::byte{0xfe}, std::byte{0xd7}, std::byte{0xab}, std::byte{0x76},
    std::byte{0xca}, std::byte{0x82}, std::byte{0xc9}, std::byte{0x7d}, std::byte{0xfa}, std::byte{0x59}, std::byte{0x47}, std::byte{0xf0}, std::byte{0xad}, std::byte{0xd4}, std::byte{0xa2}, std::byte{0xaf}, std::byte{0x9c}, std::byte{0xa4}, std::byte{0x72}, std::byte{0xc0},
    std::byte{0xb7}, std::byte{0xfd}, std::byte{0x93}, std::byte{0x26}, std::byte{0x36}, std::byte{0x3f}, std::byte{0xf7}, std::byte{0xcc}, std::byte{0x34}, std::byte{0xa5}, std::byte{0xe5}, std::byte{0xf1}, std::byte{0x71}, std::byte{0xd8}, std::byte{0x31}, std::byte{0x15},
    std::byte{0x04}, std::byte{0xc7}, std::byte{0x23}, std::byte{0xc3}, std::byte{0x18}, std::byte{0x96}, std::byte{0x05}, std::byte{0x9a}, std::byte{0x07}, std::byte{0x12}, std::byte{0x80}, std::byte{0xe2}, std::byte{0xeb}, std::byte{0x27}, std::byte{0xb2}, std::byte{0x75},
    std::byte{0x09}, std::byte{0x83}, std::byte{0x2c}, std::byte{0x1a}, std::byte{0x1b}, std::byte{0x6e}, std::byte{0x5a}, std::byte{0xa0}, std::byte{0x52}, std::byte{0x3b}, std::byte{0xd6}, std::byte{0xb3}, std::byte{0x29}, std::byte{0xe3}, std::byte{0x2f}, std::byte{0x84},
    std::byte{0x53}, std::byte{0xd1}, std::byte{0x00}, std::byte{0xed}, std::byte{0x20}, std::byte{0xfc}, std::byte{0xb1}, std::byte{0x5b}, std::byte{0x6a}, std::byte{0xcb}, std::byte{0xbe}, std::byte{0x39}, std::byte{0x4a}, std::byte{0x4c}, std::byte{0x58}, std::byte{0xcf},
    std::byte{0xd0}, std::byte{0xef}, std::byte{0xaa}, std::byte{0xfb}, std::byte{0x43}, std::byte{0x4d}, std::byte{0x33}, std::byte{0x85}, std::byte{0x45}, std::byte{0xf9}, std::byte{0x02}, std::byte{0x7f}, std::byte{0x50}, std::byte{0x3c}, std::byte{0x9f}, std::byte{0xa8},
    std::byte{0x51}, std::byte{0xa3}, std::byte{0x40}, std::byte{0x8f}, std::byte{0x92}, std::byte{0x9d}, std::byte{0x38}, std::byte{0xf5}, std::byte{0xbc}, std::byte{0xb6}, std::byte{0xda}, std::byte{0x21}, std::byte{0x10}, std::byte{0xff}, std::byte{0xf3}, std::byte{0xd2},
    std::byte{0xcd}, std::byte{0x0c}, std::byte{0x13}, std::byte{0xec}, std::byte{0x5f}, std::byte{0x97}, std::byte{0x44}, std::byte{0x17}, std::byte{0xc4}, std::byte{0xa7}, std::byte{0x7e}, std::byte{0x3d}, std::byte{0x64}, std::byte{0x5d}, std::byte{0x19}, std::byte{0x73},
    std::byte{0x60}, std::byte{0x81}, std::byte{0x4f}, std::byte{0xdc}, std::byte{0x22}, std::byte{0x2a}, std::byte{0x90}, std::byte{0x88}, std::byte{0x46}, std::byte{0xee}, std::byte{0xb8}, std::byte{0x14}, std::byte{0xde}, std::byte{0x5e}, std::byte{0x0b}, std::byte{0xdb},
    std::byte{0xe0}, std::byte{0x32}, std::byte{0x3a}, std::byte{0x0a}, std::byte{0x49}, std::byte{0x06}, std::byte{0x24}, std::byte{0x5c}, std::byte{0xc2}, std::byte{0xd3}, std::byte{0xac}, std::byte{0x62}, std::byte{0x91}, std::byte{0x95}, std::byte{0xe4}, std::byte{0x79},
    std::byte{0xe7}, std::byte{0xc8}, std::byte{0x37}, std::byte{0x6d}, std::byte{0x8d}, std::byte{0xd5}, std::byte{0x4e}, std::byte{0xa9}, std::byte{0x6c}, std::byte{0x56}, std::byte{0xf4}, std::byte{0xea}, std::byte{0x65}, std::byte{0x7a}, std::byte{0xae}, std::byte{0x08},
    std::byte{0xba}, std::byte{0x78}, std::byte{0x25}, std::byte{0x2e}, std::byte{0x1c}, std::byte{0xa6}, std::byte{0xb4}, std::byte{0xc6}, std::byte{0xe8}, std::byte{0xdd}, std::byte{0x74}, std::byte{0x1f}, std::byte{0x4b}, std::byte{0xbd}, std::byte{0x8b}, std::byte{0x8a},
    std::byte{0x70}, std::byte{0x3e}, std::byte{0xb5}, std::byte{0x66}, std::byte{0x48}, std::byte{0x03}, std::byte{0xf6}, std::byte{0x0e}, std::byte{0x61}, std::byte{0x35}, std::byte{0x57}, std::byte{0xb9}, std::byte{0x86}, std::byte{0xc1}, std::byte{0x1d}, std::byte{0x9e},
    std::byte{0xe1}, std::byte{0xf8}, std::byte{0x98}, std::byte{0x11}, std::byte{0x69}, std::byte{0xd9}, std::byte{0x8e}, std::byte{0x94}, std::byte{0x9b}, std::byte{0x1e}, std::byte{0x87}, std::byte{0xe9}, std::byte{0xce}, std::byte{0x55}, std::byte{0x28}, std::byte{0xdf},
    std::byte{0x8c}, std::byte{0xa1}, std::byte{0x89}, std::byte{0x0d}, std::byte{0xbf}, std::byte{0xe6}, std::byte{0x42}, std::byte{0x68}, std::byte{0x41}, std::byte{0x99}, std::byte{0x2d}, std::byte{0x0f}, std::byte{0xb0}, std::byte{0x54}, std::byte{0xbb}, std::byte{0x16}};

    int DDT[256][256] = {0};
    int out1;
    int out2;
    int indiff;
    int outdiff;


    for (int in1 = 0; in1<256; in1++){
        out1 = int (s_box[in1]);
        for (int in2 = 0; in2<256; in2++){
            out2 = int (s_box[in2]);
            indiff = in1 ^ in2;
            outdiff = int(out1) ^ int(out2);
            DDT[indiff][outdiff] += 1;
        }
    }

    vector<vector<double>> DDTPower(256, vector<double>(256, 0));
    for (int i =0; i<256; i++){
        for (int j = 0; j<256; j++){
            if (DDT[i][j] == 0){
                DDTPower[i][j] = 0;
            }
            else if (DDT[i][j] == 2){
                DDTPower[i][j] = pow(2,-7);
            }
            else if (DDT[i][j] == 4){
                DDTPower[i][j] = pow(2,-6);
            }
        }
    }

    byte mult2[256] = {std::byte{0x00}, std::byte{0x02}, std::byte{0x04}, std::byte{0x06}, std::byte{0x08}, std::byte{0x0a}, std::byte{0x0c}, std::byte{0x0e}, std::byte{0x10}, std::byte{0x12}, std::byte{0x14}, std::byte{0x16}, std::byte{0x18}, std::byte{0x1a}, std::byte{0x1c}, std::byte{0x1e},
    std::byte{0x20}, std::byte{0x22}, std::byte{0x24}, std::byte{0x26}, std::byte{0x28}, std::byte{0x2a}, std::byte{0x2c}, std::byte{0x2e}, std::byte{0x30}, std::byte{0x32}, std::byte{0x34}, std::byte{0x36}, std::byte{0x38}, std::byte{0x3a}, std::byte{0x3c}, std::byte{0x3e},
    std::byte{0x40}, std::byte{0x42}, std::byte{0x44}, std::byte{0x46}, std::byte{0x48}, std::byte{0x4a}, std::byte{0x4c}, std::byte{0x4e}, std::byte{0x50}, std::byte{0x52}, std::byte{0x54}, std::byte{0x56}, std::byte{0x58}, std::byte{0x5a}, std::byte{0x5c}, std::byte{0x5e},
    std::byte{0x60}, std::byte{0x62}, std::byte{0x64}, std::byte{0x66}, std::byte{0x68}, std::byte{0x6a}, std::byte{0x6c}, std::byte{0x6e}, std::byte{0x70}, std::byte{0x72}, std::byte{0x74}, std::byte{0x76}, std::byte{0x78}, std::byte{0x7a}, std::byte{0x7c}, std::byte{0x7e},
    std::byte{0x80}, std::byte{0x82}, std::byte{0x84}, std::byte{0x86}, std::byte{0x88}, std::byte{0x8a}, std::byte{0x8c}, std::byte{0x8e}, std::byte{0x90}, std::byte{0x92}, std::byte{0x94}, std::byte{0x96}, std::byte{0x98}, std::byte{0x9a}, std::byte{0x9c}, std::byte{0x9e},
    std::byte{0xa0}, std::byte{0xa2}, std::byte{0xa4}, std::byte{0xa6}, std::byte{0xa8}, std::byte{0xaa}, std::byte{0xac}, std::byte{0xae}, std::byte{0xb0}, std::byte{0xb2}, std::byte{0xb4}, std::byte{0xb6}, std::byte{0xb8}, std::byte{0xba}, std::byte{0xbc}, std::byte{0xbe},
    std::byte{0xc0}, std::byte{0xc2}, std::byte{0xc4}, std::byte{0xc6}, std::byte{0xc8}, std::byte{0xca}, std::byte{0xcc}, std::byte{0xce}, std::byte{0xd0}, std::byte{0xd2}, std::byte{0xd4}, std::byte{0xd6}, std::byte{0xd8}, std::byte{0xda}, std::byte{0xdc}, std::byte{0xde},
    std::byte{0xe0}, std::byte{0xe2}, std::byte{0xe4}, std::byte{0xe6}, std::byte{0xe8}, std::byte{0xea}, std::byte{0xec}, std::byte{0xee}, std::byte{0xf0}, std::byte{0xf2}, std::byte{0xf4}, std::byte{0xf6}, std::byte{0xf8}, std::byte{0xfa}, std::byte{0xfc}, std::byte{0xfe},
    std::byte{0x1b}, std::byte{0x19}, std::byte{0x1f}, std::byte{0x1d}, std::byte{0x13}, std::byte{0x11}, std::byte{0x17}, std::byte{0x15}, std::byte{0x0b}, std::byte{0x09}, std::byte{0x0f}, std::byte{0x0d}, std::byte{0x03}, std::byte{0x01}, std::byte{0x07}, std::byte{0x05},
    std::byte{0x3b}, std::byte{0x39}, std::byte{0x3f}, std::byte{0x3d}, std::byte{0x33}, std::byte{0x31}, std::byte{0x37}, std::byte{0x35}, std::byte{0x2b}, std::byte{0x29}, std::byte{0x2f}, std::byte{0x2d}, std::byte{0x23}, std::byte{0x21}, std::byte{0x27}, std::byte{0x25},
    std::byte{0x5b}, std::byte{0x59}, std::byte{0x5f}, std::byte{0x5d}, std::byte{0x53}, std::byte{0x51}, std::byte{0x57}, std::byte{0x55}, std::byte{0x4b}, std::byte{0x49}, std::byte{0x4f}, std::byte{0x4d}, std::byte{0x43}, std::byte{0x41}, std::byte{0x47}, std::byte{0x45},
    std::byte{0x7b}, std::byte{0x79}, std::byte{0x7f}, std::byte{0x7d}, std::byte{0x73}, std::byte{0x71}, std::byte{0x77}, std::byte{0x75}, std::byte{0x6b}, std::byte{0x69}, std::byte{0x6f}, std::byte{0x6d}, std::byte{0x63}, std::byte{0x61}, std::byte{0x67}, std::byte{0x65},
    std::byte{0x9b}, std::byte{0x99}, std::byte{0x9f}, std::byte{0x9d}, std::byte{0x93}, std::byte{0x91}, std::byte{0x97}, std::byte{0x95}, std::byte{0x8b}, std::byte{0x89}, std::byte{0x8f}, std::byte{0x8d}, std::byte{0x83}, std::byte{0x81}, std::byte{0x87}, std::byte{0x85},
    std::byte{0xbb}, std::byte{0xb9}, std::byte{0xbf}, std::byte{0xbd}, std::byte{0xb3}, std::byte{0xb1}, std::byte{0xb7}, std::byte{0xb5}, std::byte{0xab}, std::byte{0xa9}, std::byte{0xaf}, std::byte{0xad}, std::byte{0xa3}, std::byte{0xa1}, std::byte{0xa7}, std::byte{0xa5},
    std::byte{0xdb}, std::byte{0xd9}, std::byte{0xdf}, std::byte{0xdd}, std::byte{0xd3}, std::byte{0xd1}, std::byte{0xd7}, std::byte{0xd5}, std::byte{0xcb}, std::byte{0xc9}, std::byte{0xcf}, std::byte{0xcd}, std::byte{0xc3}, std::byte{0xc1}, std::byte{0xc7}, std::byte{0xc5},
    std::byte{0xfb}, std::byte{0xf9}, std::byte{0xff}, std::byte{0xfd}, std::byte{0xf3}, std::byte{0xf1}, std::byte{0xf7}, std::byte{0xf5}, std::byte{0xeb}, std::byte{0xe9}, std::byte{0xef}, std::byte{0xed}, std::byte{0xe3}, std::byte{0xe1}, std::byte{0xe7}, std::byte{0xe5}};

    byte mult3[256] = {std::byte{0x00}, std::byte{0x03}, std::byte{0x06}, std::byte{0x05}, std::byte{0x0c}, std::byte{0x0f}, std::byte{0x0a}, std::byte{0x09}, std::byte{0x18}, std::byte{0x1b}, std::byte{0x1e}, std::byte{0x1d}, std::byte{0x14}, std::byte{0x17}, std::byte{0x12}, std::byte{0x11},
    std::byte{0x30}, std::byte{0x33}, std::byte{0x36}, std::byte{0x35}, std::byte{0x3c}, std::byte{0x3f}, std::byte{0x3a}, std::byte{0x39}, std::byte{0x28}, std::byte{0x2b}, std::byte{0x2e}, std::byte{0x2d}, std::byte{0x24}, std::byte{0x27}, std::byte{0x22}, std::byte{0x21},
    std::byte{0x60}, std::byte{0x63}, std::byte{0x66}, std::byte{0x65}, std::byte{0x6c}, std::byte{0x6f}, std::byte{0x6a}, std::byte{0x69}, std::byte{0x78}, std::byte{0x7b}, std::byte{0x7e}, std::byte{0x7d}, std::byte{0x74}, std::byte{0x77}, std::byte{0x72}, std::byte{0x71},
    std::byte{0x50}, std::byte{0x53}, std::byte{0x56}, std::byte{0x55}, std::byte{0x5c}, std::byte{0x5f}, std::byte{0x5a}, std::byte{0x59}, std::byte{0x48}, std::byte{0x4b}, std::byte{0x4e}, std::byte{0x4d}, std::byte{0x44}, std::byte{0x47}, std::byte{0x42}, std::byte{0x41},
    std::byte{0xc0}, std::byte{0xc3}, std::byte{0xc6}, std::byte{0xc5}, std::byte{0xcc}, std::byte{0xcf}, std::byte{0xca}, std::byte{0xc9}, std::byte{0xd8}, std::byte{0xdb}, std::byte{0xde}, std::byte{0xdd}, std::byte{0xd4}, std::byte{0xd7}, std::byte{0xd2}, std::byte{0xd1},
    std::byte{0xf0}, std::byte{0xf3}, std::byte{0xf6}, std::byte{0xf5}, std::byte{0xfc}, std::byte{0xff}, std::byte{0xfa}, std::byte{0xf9}, std::byte{0xe8}, std::byte{0xeb}, std::byte{0xee}, std::byte{0xed}, std::byte{0xe4}, std::byte{0xe7}, std::byte{0xe2}, std::byte{0xe1},
    std::byte{0xa0}, std::byte{0xa3}, std::byte{0xa6}, std::byte{0xa5}, std::byte{0xac}, std::byte{0xaf}, std::byte{0xaa}, std::byte{0xa9}, std::byte{0xb8}, std::byte{0xbb}, std::byte{0xbe}, std::byte{0xbd}, std::byte{0xb4}, std::byte{0xb7}, std::byte{0xb2}, std::byte{0xb1},
    std::byte{0x90}, std::byte{0x93}, std::byte{0x96}, std::byte{0x95}, std::byte{0x9c}, std::byte{0x9f}, std::byte{0x9a}, std::byte{0x99}, std::byte{0x88}, std::byte{0x8b}, std::byte{0x8e}, std::byte{0x8d}, std::byte{0x84}, std::byte{0x87}, std::byte{0x82}, std::byte{0x81},
    std::byte{0x9b}, std::byte{0x98}, std::byte{0x9d}, std::byte{0x9e}, std::byte{0x97}, std::byte{0x94}, std::byte{0x91}, std::byte{0x92}, std::byte{0x83}, std::byte{0x80}, std::byte{0x85}, std::byte{0x86}, std::byte{0x8f}, std::byte{0x8c}, std::byte{0x89}, std::byte{0x8a},
    std::byte{0xab}, std::byte{0xa8}, std::byte{0xad}, std::byte{0xae}, std::byte{0xa7}, std::byte{0xa4}, std::byte{0xa1}, std::byte{0xa2}, std::byte{0xb3}, std::byte{0xb0}, std::byte{0xb5}, std::byte{0xb6}, std::byte{0xbf}, std::byte{0xbc}, std::byte{0xb9}, std::byte{0xba},
    std::byte{0xfb}, std::byte{0xf8}, std::byte{0xfd}, std::byte{0xfe}, std::byte{0xf7}, std::byte{0xf4}, std::byte{0xf1}, std::byte{0xf2}, std::byte{0xe3}, std::byte{0xe0}, std::byte{0xe5}, std::byte{0xe6}, std::byte{0xef}, std::byte{0xec}, std::byte{0xe9}, std::byte{0xea},
    std::byte{0xcb}, std::byte{0xc8}, std::byte{0xcd}, std::byte{0xce}, std::byte{0xc7}, std::byte{0xc4}, std::byte{0xc1}, std::byte{0xc2}, std::byte{0xd3}, std::byte{0xd0}, std::byte{0xd5}, std::byte{0xd6}, std::byte{0xdf}, std::byte{0xdc}, std::byte{0xd9}, std::byte{0xda},
    std::byte{0x5b}, std::byte{0x58}, std::byte{0x5d}, std::byte{0x5e}, std::byte{0x57}, std::byte{0x54}, std::byte{0x51}, std::byte{0x52}, std::byte{0x43}, std::byte{0x40}, std::byte{0x45}, std::byte{0x46}, std::byte{0x4f}, std::byte{0x4c}, std::byte{0x49}, std::byte{0x4a},
    std::byte{0x6b}, std::byte{0x68}, std::byte{0x6d}, std::byte{0x6e}, std::byte{0x67}, std::byte{0x64}, std::byte{0x61}, std::byte{0x62}, std::byte{0x73}, std::byte{0x70}, std::byte{0x75}, std::byte{0x76}, std::byte{0x7f}, std::byte{0x7c}, std::byte{0x79}, std::byte{0x7a},
    std::byte{0x3b}, std::byte{0x38}, std::byte{0x3d}, std::byte{0x3e}, std::byte{0x37}, std::byte{0x34}, std::byte{0x31}, std::byte{0x32}, std::byte{0x23}, std::byte{0x20}, std::byte{0x25}, std::byte{0x26}, std::byte{0x2f}, std::byte{0x2c}, std::byte{0x29}, std::byte{0x2a},
    std::byte{0x0b}, std::byte{0x08}, std::byte{0x0d}, std::byte{0x0e}, std::byte{0x07}, std::byte{0x04}, std::byte{0x01}, std::byte{0x02}, std::byte{0x13}, std::byte{0x10}, std::byte{0x15}, std::byte{0x16}, std::byte{0x1f}, std::byte{0x1c}, std::byte{0x19}, std::byte{0x1a}};

    unsigned mult3_int[256];
    unsigned mult2_int[256];
    for (unsigned x = 0; x<256; x++){
        mult3_int[x] = (unsigned) mult3[x];
        mult2_int[x] = (unsigned) mult2[x];
    }

    // make list of possible outputs over sbox, so that we dont have to check everytime later, saves us time
    vector<vector<int>> possible_out_list;
    vector<int> empty_list(127, 0);
    possible_out_list.push_back(empty_list);
    for (int in = 1; in<256; in++){
        vector<int> temp;
        for (int out = 0; out<256; out++){
            if (DDT[in][out] != 0){
                temp.push_back(out);
            }
        }
        possible_out_list.push_back(temp);
    }

    
    int num_k_in_batch = in4_end - in4_start + 1;
    size_t batch_bytes = (size_t)num_k_in_batch * array_bytes;

    const double* h_batch_start = h_fwht_in4_precompute + ((long long)(in4_start - 1) * N_ELEMENTS);
    cudaMemcpy(d_fwht_in4_precompute, h_batch_start, batch_bytes, cudaMemcpyHostToDevice);

    void* argsA[] = { &d_in2, &total_blocks_A };
    void* argsB[] = { &d_in3, &total_blocks_A };

    uint8_t actual_out;
    uint8_t first_cor;
    uint8_t second_cor;
    uint8_t third_cor;


    for (int in2 = next_in2; in2<256; in2++) {
        fill(h_in2.begin(), h_in2.end(), 0.0);
        for (size_t out2 =0; out2<127; out2++){
            actual_out = possible_out_list[in2][out2];
            first_cor = mult3_int[actual_out];
            second_cor = mult2_int[actual_out];
            third_cor = actual_out;
            h_in2[first_cor << 16 | second_cor << 8 | third_cor] = (DDTPower[in2][actual_out]);
        }
        cudaMemcpy(d_in2, h_in2.data(), array_bytes, cudaMemcpyHostToDevice); // HIER EERST NOG BERKENING DOEN VOOR WAT d_A = d_in2 uberhaupt is
        cudaLaunchCooperativeKernel((void*)fwhtInPlaceKernel, total_blocks_A, threadsPerBlock, argsA);

        for (int in3 = 1; in3<256; in3++) {
            fill(h_in3.begin(), h_in3.end(), 0.0);
            for (size_t out3 =0; out3<127; out3++){
                actual_out = possible_out_list[in3][out3];
                first_cor = actual_out;
                second_cor = mult3_int[actual_out];
                third_cor = mult2_int[actual_out];
                h_in3[first_cor << 16 | second_cor << 8 | third_cor] = (DDTPower[in3][actual_out]);
            }
            cudaMemcpy(d_in3, h_in3.data(), array_bytes, cudaMemcpyHostToDevice);
            cudaLaunchCooperativeKernel((void*)fwhtInPlaceKernel, total_blocks_A, threadsPerBlock, argsB);

            for (int in4 = in4_start; in4<= in4_end; in4++) {
                int in4_local_index = in4 - in4_start;

                void* argsFinal[] = { &d_in1, &d_in2, &d_in3, &d_fwht_in4_precompute, &d_out_workspace, &d_globalMax, &in4_local_index, &total_blocks_Final };
                cudaLaunchCooperativeKernel((void*)multiply4WayAndFinalFwhtKernel, total_blocks_Final, threadsPerBlock, argsFinal);
            }
        }
        // save the checkpoint
        double h_max_after_in2 = -1;
        cudaMemcpy(&h_max_after_in2, d_globalMax, sizeof(double), cudaMemcpyDeviceToHost);
        ofstream myfile;
        myfile.open ("checkpoint_" + to_string(in1) + ".txt", ios::trunc);
        myfile << to_string(in2 + 1) << "\n";
        myfile << to_string(h_max_after_in2) << "\n";
        myfile.close();
    }
}

int main(int argc, char *argv[]) {
    byte s_box[256] = {std::byte{0x63}, std::byte{0x7c}, std::byte{0x77}, std::byte{0x7b}, std::byte{0xf2}, std::byte{0x6b}, std::byte{0x6f}, std::byte{0xc5}, std::byte{0x30}, std::byte{0x01}, std::byte{0x67}, std::byte{0x2b}, std::byte{0xfe}, std::byte{0xd7}, std::byte{0xab}, std::byte{0x76},
    std::byte{0xca}, std::byte{0x82}, std::byte{0xc9}, std::byte{0x7d}, std::byte{0xfa}, std::byte{0x59}, std::byte{0x47}, std::byte{0xf0}, std::byte{0xad}, std::byte{0xd4}, std::byte{0xa2}, std::byte{0xaf}, std::byte{0x9c}, std::byte{0xa4}, std::byte{0x72}, std::byte{0xc0},
    std::byte{0xb7}, std::byte{0xfd}, std::byte{0x93}, std::byte{0x26}, std::byte{0x36}, std::byte{0x3f}, std::byte{0xf7}, std::byte{0xcc}, std::byte{0x34}, std::byte{0xa5}, std::byte{0xe5}, std::byte{0xf1}, std::byte{0x71}, std::byte{0xd8}, std::byte{0x31}, std::byte{0x15},
    std::byte{0x04}, std::byte{0xc7}, std::byte{0x23}, std::byte{0xc3}, std::byte{0x18}, std::byte{0x96}, std::byte{0x05}, std::byte{0x9a}, std::byte{0x07}, std::byte{0x12}, std::byte{0x80}, std::byte{0xe2}, std::byte{0xeb}, std::byte{0x27}, std::byte{0xb2}, std::byte{0x75},
    std::byte{0x09}, std::byte{0x83}, std::byte{0x2c}, std::byte{0x1a}, std::byte{0x1b}, std::byte{0x6e}, std::byte{0x5a}, std::byte{0xa0}, std::byte{0x52}, std::byte{0x3b}, std::byte{0xd6}, std::byte{0xb3}, std::byte{0x29}, std::byte{0xe3}, std::byte{0x2f}, std::byte{0x84},
    std::byte{0x53}, std::byte{0xd1}, std::byte{0x00}, std::byte{0xed}, std::byte{0x20}, std::byte{0xfc}, std::byte{0xb1}, std::byte{0x5b}, std::byte{0x6a}, std::byte{0xcb}, std::byte{0xbe}, std::byte{0x39}, std::byte{0x4a}, std::byte{0x4c}, std::byte{0x58}, std::byte{0xcf},
    std::byte{0xd0}, std::byte{0xef}, std::byte{0xaa}, std::byte{0xfb}, std::byte{0x43}, std::byte{0x4d}, std::byte{0x33}, std::byte{0x85}, std::byte{0x45}, std::byte{0xf9}, std::byte{0x02}, std::byte{0x7f}, std::byte{0x50}, std::byte{0x3c}, std::byte{0x9f}, std::byte{0xa8},
    std::byte{0x51}, std::byte{0xa3}, std::byte{0x40}, std::byte{0x8f}, std::byte{0x92}, std::byte{0x9d}, std::byte{0x38}, std::byte{0xf5}, std::byte{0xbc}, std::byte{0xb6}, std::byte{0xda}, std::byte{0x21}, std::byte{0x10}, std::byte{0xff}, std::byte{0xf3}, std::byte{0xd2},
    std::byte{0xcd}, std::byte{0x0c}, std::byte{0x13}, std::byte{0xec}, std::byte{0x5f}, std::byte{0x97}, std::byte{0x44}, std::byte{0x17}, std::byte{0xc4}, std::byte{0xa7}, std::byte{0x7e}, std::byte{0x3d}, std::byte{0x64}, std::byte{0x5d}, std::byte{0x19}, std::byte{0x73},
    std::byte{0x60}, std::byte{0x81}, std::byte{0x4f}, std::byte{0xdc}, std::byte{0x22}, std::byte{0x2a}, std::byte{0x90}, std::byte{0x88}, std::byte{0x46}, std::byte{0xee}, std::byte{0xb8}, std::byte{0x14}, std::byte{0xde}, std::byte{0x5e}, std::byte{0x0b}, std::byte{0xdb},
    std::byte{0xe0}, std::byte{0x32}, std::byte{0x3a}, std::byte{0x0a}, std::byte{0x49}, std::byte{0x06}, std::byte{0x24}, std::byte{0x5c}, std::byte{0xc2}, std::byte{0xd3}, std::byte{0xac}, std::byte{0x62}, std::byte{0x91}, std::byte{0x95}, std::byte{0xe4}, std::byte{0x79},
    std::byte{0xe7}, std::byte{0xc8}, std::byte{0x37}, std::byte{0x6d}, std::byte{0x8d}, std::byte{0xd5}, std::byte{0x4e}, std::byte{0xa9}, std::byte{0x6c}, std::byte{0x56}, std::byte{0xf4}, std::byte{0xea}, std::byte{0x65}, std::byte{0x7a}, std::byte{0xae}, std::byte{0x08},
    std::byte{0xba}, std::byte{0x78}, std::byte{0x25}, std::byte{0x2e}, std::byte{0x1c}, std::byte{0xa6}, std::byte{0xb4}, std::byte{0xc6}, std::byte{0xe8}, std::byte{0xdd}, std::byte{0x74}, std::byte{0x1f}, std::byte{0x4b}, std::byte{0xbd}, std::byte{0x8b}, std::byte{0x8a},
    std::byte{0x70}, std::byte{0x3e}, std::byte{0xb5}, std::byte{0x66}, std::byte{0x48}, std::byte{0x03}, std::byte{0xf6}, std::byte{0x0e}, std::byte{0x61}, std::byte{0x35}, std::byte{0x57}, std::byte{0xb9}, std::byte{0x86}, std::byte{0xc1}, std::byte{0x1d}, std::byte{0x9e},
    std::byte{0xe1}, std::byte{0xf8}, std::byte{0x98}, std::byte{0x11}, std::byte{0x69}, std::byte{0xd9}, std::byte{0x8e}, std::byte{0x94}, std::byte{0x9b}, std::byte{0x1e}, std::byte{0x87}, std::byte{0xe9}, std::byte{0xce}, std::byte{0x55}, std::byte{0x28}, std::byte{0xdf},
    std::byte{0x8c}, std::byte{0xa1}, std::byte{0x89}, std::byte{0x0d}, std::byte{0xbf}, std::byte{0xe6}, std::byte{0x42}, std::byte{0x68}, std::byte{0x41}, std::byte{0x99}, std::byte{0x2d}, std::byte{0x0f}, std::byte{0xb0}, std::byte{0x54}, std::byte{0xbb}, std::byte{0x16}};

    int DDT[256][256] = {0};
    int out1;
    int out2;
    int indiff;
    int outdiff;


    for (int in1 = 0; in1<256; in1++){
        out1 = int (s_box[in1]);
        for (int in2 = 0; in2<256; in2++){
            out2 = int (s_box[in2]);
            indiff = in1 ^ in2;
            outdiff = int(out1) ^ int(out2);
            DDT[indiff][outdiff] += 1;
        }
    }

    vector<vector<double>> DDTPower(256, vector<double>(256, 0));
    for (int i =0; i<256; i++){
        for (int j = 0; j<256; j++){
            if (DDT[i][j] == 0){
                DDTPower[i][j] = 0;
            }
            else if (DDT[i][j] == 2){
                DDTPower[i][j] = pow(2,-7);
            }
            else if (DDT[i][j] == 4){
                DDTPower[i][j] = pow(2,-6);
            }
        }
    }

    byte mult2[256] = {std::byte{0x00}, std::byte{0x02}, std::byte{0x04}, std::byte{0x06}, std::byte{0x08}, std::byte{0x0a}, std::byte{0x0c}, std::byte{0x0e}, std::byte{0x10}, std::byte{0x12}, std::byte{0x14}, std::byte{0x16}, std::byte{0x18}, std::byte{0x1a}, std::byte{0x1c}, std::byte{0x1e},
    std::byte{0x20}, std::byte{0x22}, std::byte{0x24}, std::byte{0x26}, std::byte{0x28}, std::byte{0x2a}, std::byte{0x2c}, std::byte{0x2e}, std::byte{0x30}, std::byte{0x32}, std::byte{0x34}, std::byte{0x36}, std::byte{0x38}, std::byte{0x3a}, std::byte{0x3c}, std::byte{0x3e},
    std::byte{0x40}, std::byte{0x42}, std::byte{0x44}, std::byte{0x46}, std::byte{0x48}, std::byte{0x4a}, std::byte{0x4c}, std::byte{0x4e}, std::byte{0x50}, std::byte{0x52}, std::byte{0x54}, std::byte{0x56}, std::byte{0x58}, std::byte{0x5a}, std::byte{0x5c}, std::byte{0x5e},
    std::byte{0x60}, std::byte{0x62}, std::byte{0x64}, std::byte{0x66}, std::byte{0x68}, std::byte{0x6a}, std::byte{0x6c}, std::byte{0x6e}, std::byte{0x70}, std::byte{0x72}, std::byte{0x74}, std::byte{0x76}, std::byte{0x78}, std::byte{0x7a}, std::byte{0x7c}, std::byte{0x7e},
    std::byte{0x80}, std::byte{0x82}, std::byte{0x84}, std::byte{0x86}, std::byte{0x88}, std::byte{0x8a}, std::byte{0x8c}, std::byte{0x8e}, std::byte{0x90}, std::byte{0x92}, std::byte{0x94}, std::byte{0x96}, std::byte{0x98}, std::byte{0x9a}, std::byte{0x9c}, std::byte{0x9e},
    std::byte{0xa0}, std::byte{0xa2}, std::byte{0xa4}, std::byte{0xa6}, std::byte{0xa8}, std::byte{0xaa}, std::byte{0xac}, std::byte{0xae}, std::byte{0xb0}, std::byte{0xb2}, std::byte{0xb4}, std::byte{0xb6}, std::byte{0xb8}, std::byte{0xba}, std::byte{0xbc}, std::byte{0xbe},
    std::byte{0xc0}, std::byte{0xc2}, std::byte{0xc4}, std::byte{0xc6}, std::byte{0xc8}, std::byte{0xca}, std::byte{0xcc}, std::byte{0xce}, std::byte{0xd0}, std::byte{0xd2}, std::byte{0xd4}, std::byte{0xd6}, std::byte{0xd8}, std::byte{0xda}, std::byte{0xdc}, std::byte{0xde},
    std::byte{0xe0}, std::byte{0xe2}, std::byte{0xe4}, std::byte{0xe6}, std::byte{0xe8}, std::byte{0xea}, std::byte{0xec}, std::byte{0xee}, std::byte{0xf0}, std::byte{0xf2}, std::byte{0xf4}, std::byte{0xf6}, std::byte{0xf8}, std::byte{0xfa}, std::byte{0xfc}, std::byte{0xfe},
    std::byte{0x1b}, std::byte{0x19}, std::byte{0x1f}, std::byte{0x1d}, std::byte{0x13}, std::byte{0x11}, std::byte{0x17}, std::byte{0x15}, std::byte{0x0b}, std::byte{0x09}, std::byte{0x0f}, std::byte{0x0d}, std::byte{0x03}, std::byte{0x01}, std::byte{0x07}, std::byte{0x05},
    std::byte{0x3b}, std::byte{0x39}, std::byte{0x3f}, std::byte{0x3d}, std::byte{0x33}, std::byte{0x31}, std::byte{0x37}, std::byte{0x35}, std::byte{0x2b}, std::byte{0x29}, std::byte{0x2f}, std::byte{0x2d}, std::byte{0x23}, std::byte{0x21}, std::byte{0x27}, std::byte{0x25},
    std::byte{0x5b}, std::byte{0x59}, std::byte{0x5f}, std::byte{0x5d}, std::byte{0x53}, std::byte{0x51}, std::byte{0x57}, std::byte{0x55}, std::byte{0x4b}, std::byte{0x49}, std::byte{0x4f}, std::byte{0x4d}, std::byte{0x43}, std::byte{0x41}, std::byte{0x47}, std::byte{0x45},
    std::byte{0x7b}, std::byte{0x79}, std::byte{0x7f}, std::byte{0x7d}, std::byte{0x73}, std::byte{0x71}, std::byte{0x77}, std::byte{0x75}, std::byte{0x6b}, std::byte{0x69}, std::byte{0x6f}, std::byte{0x6d}, std::byte{0x63}, std::byte{0x61}, std::byte{0x67}, std::byte{0x65},
    std::byte{0x9b}, std::byte{0x99}, std::byte{0x9f}, std::byte{0x9d}, std::byte{0x93}, std::byte{0x91}, std::byte{0x97}, std::byte{0x95}, std::byte{0x8b}, std::byte{0x89}, std::byte{0x8f}, std::byte{0x8d}, std::byte{0x83}, std::byte{0x81}, std::byte{0x87}, std::byte{0x85},
    std::byte{0xbb}, std::byte{0xb9}, std::byte{0xbf}, std::byte{0xbd}, std::byte{0xb3}, std::byte{0xb1}, std::byte{0xb7}, std::byte{0xb5}, std::byte{0xab}, std::byte{0xa9}, std::byte{0xaf}, std::byte{0xad}, std::byte{0xa3}, std::byte{0xa1}, std::byte{0xa7}, std::byte{0xa5},
    std::byte{0xdb}, std::byte{0xd9}, std::byte{0xdf}, std::byte{0xdd}, std::byte{0xd3}, std::byte{0xd1}, std::byte{0xd7}, std::byte{0xd5}, std::byte{0xcb}, std::byte{0xc9}, std::byte{0xcf}, std::byte{0xcd}, std::byte{0xc3}, std::byte{0xc1}, std::byte{0xc7}, std::byte{0xc5},
    std::byte{0xfb}, std::byte{0xf9}, std::byte{0xff}, std::byte{0xfd}, std::byte{0xf3}, std::byte{0xf1}, std::byte{0xf7}, std::byte{0xf5}, std::byte{0xeb}, std::byte{0xe9}, std::byte{0xef}, std::byte{0xed}, std::byte{0xe3}, std::byte{0xe1}, std::byte{0xe7}, std::byte{0xe5}};

    byte mult3[256] = {std::byte{0x00}, std::byte{0x03}, std::byte{0x06}, std::byte{0x05}, std::byte{0x0c}, std::byte{0x0f}, std::byte{0x0a}, std::byte{0x09}, std::byte{0x18}, std::byte{0x1b}, std::byte{0x1e}, std::byte{0x1d}, std::byte{0x14}, std::byte{0x17}, std::byte{0x12}, std::byte{0x11},
    std::byte{0x30}, std::byte{0x33}, std::byte{0x36}, std::byte{0x35}, std::byte{0x3c}, std::byte{0x3f}, std::byte{0x3a}, std::byte{0x39}, std::byte{0x28}, std::byte{0x2b}, std::byte{0x2e}, std::byte{0x2d}, std::byte{0x24}, std::byte{0x27}, std::byte{0x22}, std::byte{0x21},
    std::byte{0x60}, std::byte{0x63}, std::byte{0x66}, std::byte{0x65}, std::byte{0x6c}, std::byte{0x6f}, std::byte{0x6a}, std::byte{0x69}, std::byte{0x78}, std::byte{0x7b}, std::byte{0x7e}, std::byte{0x7d}, std::byte{0x74}, std::byte{0x77}, std::byte{0x72}, std::byte{0x71},
    std::byte{0x50}, std::byte{0x53}, std::byte{0x56}, std::byte{0x55}, std::byte{0x5c}, std::byte{0x5f}, std::byte{0x5a}, std::byte{0x59}, std::byte{0x48}, std::byte{0x4b}, std::byte{0x4e}, std::byte{0x4d}, std::byte{0x44}, std::byte{0x47}, std::byte{0x42}, std::byte{0x41},
    std::byte{0xc0}, std::byte{0xc3}, std::byte{0xc6}, std::byte{0xc5}, std::byte{0xcc}, std::byte{0xcf}, std::byte{0xca}, std::byte{0xc9}, std::byte{0xd8}, std::byte{0xdb}, std::byte{0xde}, std::byte{0xdd}, std::byte{0xd4}, std::byte{0xd7}, std::byte{0xd2}, std::byte{0xd1},
    std::byte{0xf0}, std::byte{0xf3}, std::byte{0xf6}, std::byte{0xf5}, std::byte{0xfc}, std::byte{0xff}, std::byte{0xfa}, std::byte{0xf9}, std::byte{0xe8}, std::byte{0xeb}, std::byte{0xee}, std::byte{0xed}, std::byte{0xe4}, std::byte{0xe7}, std::byte{0xe2}, std::byte{0xe1},
    std::byte{0xa0}, std::byte{0xa3}, std::byte{0xa6}, std::byte{0xa5}, std::byte{0xac}, std::byte{0xaf}, std::byte{0xaa}, std::byte{0xa9}, std::byte{0xb8}, std::byte{0xbb}, std::byte{0xbe}, std::byte{0xbd}, std::byte{0xb4}, std::byte{0xb7}, std::byte{0xb2}, std::byte{0xb1},
    std::byte{0x90}, std::byte{0x93}, std::byte{0x96}, std::byte{0x95}, std::byte{0x9c}, std::byte{0x9f}, std::byte{0x9a}, std::byte{0x99}, std::byte{0x88}, std::byte{0x8b}, std::byte{0x8e}, std::byte{0x8d}, std::byte{0x84}, std::byte{0x87}, std::byte{0x82}, std::byte{0x81},
    std::byte{0x9b}, std::byte{0x98}, std::byte{0x9d}, std::byte{0x9e}, std::byte{0x97}, std::byte{0x94}, std::byte{0x91}, std::byte{0x92}, std::byte{0x83}, std::byte{0x80}, std::byte{0x85}, std::byte{0x86}, std::byte{0x8f}, std::byte{0x8c}, std::byte{0x89}, std::byte{0x8a},
    std::byte{0xab}, std::byte{0xa8}, std::byte{0xad}, std::byte{0xae}, std::byte{0xa7}, std::byte{0xa4}, std::byte{0xa1}, std::byte{0xa2}, std::byte{0xb3}, std::byte{0xb0}, std::byte{0xb5}, std::byte{0xb6}, std::byte{0xbf}, std::byte{0xbc}, std::byte{0xb9}, std::byte{0xba},
    std::byte{0xfb}, std::byte{0xf8}, std::byte{0xfd}, std::byte{0xfe}, std::byte{0xf7}, std::byte{0xf4}, std::byte{0xf1}, std::byte{0xf2}, std::byte{0xe3}, std::byte{0xe0}, std::byte{0xe5}, std::byte{0xe6}, std::byte{0xef}, std::byte{0xec}, std::byte{0xe9}, std::byte{0xea},
    std::byte{0xcb}, std::byte{0xc8}, std::byte{0xcd}, std::byte{0xce}, std::byte{0xc7}, std::byte{0xc4}, std::byte{0xc1}, std::byte{0xc2}, std::byte{0xd3}, std::byte{0xd0}, std::byte{0xd5}, std::byte{0xd6}, std::byte{0xdf}, std::byte{0xdc}, std::byte{0xd9}, std::byte{0xda},
    std::byte{0x5b}, std::byte{0x58}, std::byte{0x5d}, std::byte{0x5e}, std::byte{0x57}, std::byte{0x54}, std::byte{0x51}, std::byte{0x52}, std::byte{0x43}, std::byte{0x40}, std::byte{0x45}, std::byte{0x46}, std::byte{0x4f}, std::byte{0x4c}, std::byte{0x49}, std::byte{0x4a},
    std::byte{0x6b}, std::byte{0x68}, std::byte{0x6d}, std::byte{0x6e}, std::byte{0x67}, std::byte{0x64}, std::byte{0x61}, std::byte{0x62}, std::byte{0x73}, std::byte{0x70}, std::byte{0x75}, std::byte{0x76}, std::byte{0x7f}, std::byte{0x7c}, std::byte{0x79}, std::byte{0x7a},
    std::byte{0x3b}, std::byte{0x38}, std::byte{0x3d}, std::byte{0x3e}, std::byte{0x37}, std::byte{0x34}, std::byte{0x31}, std::byte{0x32}, std::byte{0x23}, std::byte{0x20}, std::byte{0x25}, std::byte{0x26}, std::byte{0x2f}, std::byte{0x2c}, std::byte{0x29}, std::byte{0x2a},
    std::byte{0x0b}, std::byte{0x08}, std::byte{0x0d}, std::byte{0x0e}, std::byte{0x07}, std::byte{0x04}, std::byte{0x01}, std::byte{0x02}, std::byte{0x13}, std::byte{0x10}, std::byte{0x15}, std::byte{0x16}, std::byte{0x1f}, std::byte{0x1c}, std::byte{0x19}, std::byte{0x1a}};

    unsigned mult3_int[256];
    unsigned mult2_int[256];
    for (unsigned x = 0; x<256; x++){
        mult3_int[x] = (unsigned) mult3[x];
        mult2_int[x] = (unsigned) mult2[x];
    }

    // make list of possible outputs over sbox, so that we dont have to check everytime later, saves us time
    vector<vector<int>> possible_out_list;
    vector<int> empty_list(127, 0);
    possible_out_list.push_back(empty_list);
    for (int in = 1; in<256; in++){
        vector<int> temp;
        for (int out = 0; out<256; out++){
            if (DDT[in][out] != 0){
                temp.push_back(out);
            }
        }
        possible_out_list.push_back(temp);
    }


    size_t array_bytes = N_ELEMENTS * sizeof(double);

    std::cout << "Alloceren van gigantische CPU-host buffers (Pinned Memory)..." << std::endl;
    double *h_fwht_in4_precompute;
    cudaMallocHost(&h_fwht_in4_precompute, 256 * array_bytes);

    uint8_t actual_out;
    uint8_t first_cor;
    uint8_t second_cor;
    uint8_t third_cor;

    vector<double> temp_fwht(256*256*256, 0);

    for (size_t in4 = 1; in4<256; in4++){
        double* start_point  = h_fwht_in4_precompute + (in4 * N_ELEMENTS);
        fill(temp_fwht.begin(), temp_fwht.end(), 0.0);
        for (size_t out4 =0; out4<127; out4++){
            actual_out = possible_out_list[in4][out4];
            first_cor = actual_out;
            second_cor = actual_out;
            third_cor = mult3_int[actual_out];
            temp_fwht[first_cor << 16 | second_cor << 8 | third_cor] = (DDTPower[in4][actual_out]);
        }
        cpu_fwht(temp_fwht);
        memcpy(start_point, temp_fwht.data(), N_ELEMENTS * sizeof(double));
    }


    vector<double> h_in1(N_ELEMENTS, 0.0); 
    vector<double> h_in2(N_ELEMENTS, 0.0); 
    vector<double> h_in3(N_ELEMENTS, 0.0); 

    // Allocating VRAM on the GPU
    double *d_in1, *d_in2, *d_in3, *d_out_workspace, *d_globalMax;
    cudaMalloc(&d_in1, array_bytes);
    cudaMalloc(&d_in2, array_bytes);
    cudaMalloc(&d_in3, array_bytes);
    cudaMalloc(&d_out_workspace, array_bytes);
    cudaMalloc(&d_globalMax, sizeof(double));

    size_t in1 = atoi(argv[1]);
    for (size_t out1 =0; out1<127; out1++){
        actual_out = possible_out_list[in1][out1];
        first_cor = mult2_int[actual_out];
        second_cor = actual_out;
        third_cor = actual_out;
        h_in1[first_cor << 16 | second_cor << 8 | third_cor] = (DDTPower[in1][actual_out]);
    }
    cpu_fwht(h_in1);
    cudaMemcpy(d_in1, h_in1.data(), N_ELEMENTS * sizeof(double), cudaMemcpyHostToDevice);

    string filename = "checkpoint_" + string(argv[1]) + ".txt";

    string checkpoint_in;
    string checkpoint_max;
    fstream f;
    f.open(filename);
    getline(f, checkpoint_in);
    getline(f, checkpoint_max);
    f.close();
    int next_in2 = stoi(checkpoint_in);
    double h_checkpoint_max = stod(checkpoint_max);



    double *d_fwht_in4_precompute;
    cudaMalloc(&d_fwht_in4_precompute, 128 * array_bytes);

    double h_initialMax = 0.0;
    cudaMemcpy(d_globalMax, &h_initialMax, sizeof(double), cudaMemcpyHostToDevice);

    int threadsPerBlock = BLOCK_SIZE;
    int device_id = 0;
    cudaDeviceProp deviceProp;
    cudaGetDeviceProperties(&deviceProp, device_id);

    int numBlocksA = 0;
    cudaOccupancyMaxActiveBlocksPerMultiprocessor(&numBlocksA, fwhtInPlaceKernel, threadsPerBlock, 0);
    int total_blocks_A = numBlocksA * deviceProp.multiProcessorCount;

    int numBlocksFinal = 0;
    cudaOccupancyMaxActiveBlocksPerMultiprocessor(&numBlocksFinal, multiply4WayAndFinalFwhtKernel, threadsPerBlock, 0);
    int total_blocks_Final = numBlocksFinal * deviceProp.multiProcessorCount;

    runLoopsForKBatch(1, 128, h_fwht_in4_precompute, d_fwht_in4_precompute, h_in1, h_in2, h_in3, d_in1, d_in2, d_in3, d_out_workspace, d_globalMax, total_blocks_A, total_blocks_Final, threadsPerBlock, array_bytes, next_in2, in1);

    runLoopsForKBatch(129, 255, h_fwht_in4_precompute, d_fwht_in4_precompute, h_in1, h_in2, h_in3, d_in1, d_in2, d_in3, d_out_workspace, d_globalMax, total_blocks_A, total_blocks_Final, threadsPerBlock, array_bytes, next_in2, in1);

    cudaDeviceSynchronize();

    // make a checkpoint so that when the programmed is stopped, the time is not wasted
    //read in from a file what the last in2 done is, and what the maximum found so far is (file will contain line with last in, next line with max)
    
    double h_finalMax = -1;
    cudaMemcpy(&h_finalMax, d_globalMax, sizeof(double), cudaMemcpyDeviceToHost);

    // check if the checkpont one is bigger, is so take that one
    if (h_checkpoint_max > h_finalMax){
        h_finalMax = h_checkpoint_max;
    }

    h_finalMax /= N_ELEMENTS;
    double log_result = log2(h_finalMax);

    cudaFreeHost(h_fwht_in4_precompute);
    cudaFree(d_in1); cudaFree(d_in2); cudaFree(d_in3); 
    cudaFree(d_out_workspace); cudaFree(d_fwht_in4_precompute); cudaFree(d_globalMax);

    ofstream myfile;
    myfile.open ("number_4in_3out.txt", ios::app);
    myfile << std::setprecision(std::numeric_limits<double>::max_digits10) << in1 << " : " << h_finalMax << " -> 2^" << log_result << "\n";
    myfile.close();

    return 0;
}
