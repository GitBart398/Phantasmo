#include <iostream>
#include <fstream>
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>
#include <list>
#include <bits/stdc++.h>
#include <sstream>
#include "xor_convolution.hpp"
#include "fft.hpp"
using namespace std::chrono;
using namespace std;

int main(int argc, char *argv[]){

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

    vector<vector<long double>> DDTPower(256, vector<long double>(256, 0));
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

    int DDT_mult2[256][256] = {0};
    for (int in1 = 0; in1<256; in1++){
        out1 = int (s_box[in1]);
        for (int in2 = 0; in2<256; in2++){
            out2 = int (s_box[in2]);
            indiff = in1 ^ in2;
            outdiff = int(mult2[int(out1) ^ int(out2)]);
            DDT_mult2[indiff][outdiff] += 1;
        }
    }

    vector<vector<long double>> DDTPower_mult2(256, vector<long double>(256, 0));
    for (int i =0; i<256; i++){
        for (int j = 0; j<256; j++){
            if (DDT_mult2[i][j] == 0){
                DDTPower_mult2[i][j] = 0;
            }
            else if (DDT_mult2[i][j] == 2){
                DDTPower_mult2[i][j] = pow(2,-7);
            }
            else if (DDT_mult2[i][j] == 4){
                DDTPower_mult2[i][j] = pow(2,-6);
            }
        }
    }

    int DDT_mult3[256][256] = {0};
    for (int in1 = 0; in1<256; in1++){
        out1 = int (s_box[in1]);
        for (int in2 = 0; in2<256; in2++){
            out2 = int (s_box[in2]);
            indiff = in1 ^ in2;
            outdiff = int(mult3[int(out1) ^ int(out2)]);
            DDT_mult3[indiff][outdiff] += 1;
        }
    }

    vector<vector<long double>> DDTPower_mult3(256, vector<long double>(256, 0));
    for (int i =0; i<256; i++){
        for (int j = 0; j<256; j++){
            if (DDT_mult3[i][j] == 0){
                DDTPower_mult3[i][j] = 0;
            }
            else if (DDT_mult3[i][j] == 2){
                DDTPower_mult3[i][j] = pow(2,-7);
            }
            else if (DDT_mult3[i][j] == 4){
                DDTPower_mult3[i][j] = pow(2,-6);
            }
        }
    }

// %%%%%%%%%%%%%%%%%%%%%%%%%%%%% for 2 inputs %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
    
    vector<long double> best_results(4,0);

    vector<vector<int>> best_ins(4, vector<int>(2,0));

    vector<vector<int>> best_outs(4, vector<int>());
    for (int in1=1; in1<256; in1++){
        for (int in2=1; in2<256; in2++){
            vector<long double> conv_result = xor_convolution(DDTPower_mult2[in1], DDTPower_mult3[in2]);
            for (size_t current_prob=0; current_prob<conv_result.size(); current_prob++){
                if (conv_result[current_prob] > best_results[0]){
                    best_results[0] = conv_result[current_prob];
                    best_ins[0][0] = in1;
                    best_ins[0][1] = in2;
                    best_outs[0].clear();
                    vector<int> current_outs;
                    current_outs.push_back(current_prob);
                    best_outs[0] = current_outs;
                }
                else if (conv_result[current_prob] == best_results[0]){
                    best_outs[0].push_back(current_prob);
                }
            }
            conv_result = xor_convolution(DDTPower[in1], DDTPower_mult2[in2]);
            for (size_t current_prob=0; current_prob<conv_result.size(); current_prob++){
                if (conv_result[current_prob] > best_results[1]){
                    best_results[1] = conv_result[current_prob];
                    best_ins[1][0] = in1;
                    best_ins[1][1] = in2;
                    best_outs[1].clear();
                    vector<int> current_outs;
                    current_outs.push_back(current_prob);
                    best_outs[1] = current_outs;
                }
                else if (conv_result[current_prob] == best_results[1]){
                    best_outs[1].push_back(current_prob);
                }
            }
            conv_result = xor_convolution(DDTPower[in1], DDTPower[in2]);
            for (size_t current_prob=0; current_prob<conv_result.size(); current_prob++){
                if (conv_result[current_prob] > best_results[2]){
                    best_results[2] = conv_result[current_prob];
                    best_ins[2][0] = in1;
                    best_ins[2][1] = in2;
                    best_outs[2].clear();
                    vector<int> current_outs;
                    current_outs.push_back(current_prob);
                    best_outs[2] = current_outs;
                }
                else if (conv_result[current_prob] == best_results[2]){
                    best_outs[2].push_back(current_prob);
                }
            }
            conv_result = xor_convolution(DDTPower_mult3[in1], DDTPower[in2]);
            for (size_t current_prob=0; current_prob<conv_result.size(); current_prob++){
                if (conv_result[current_prob] > best_results[3]){
                    best_results[3] = conv_result[current_prob];
                    best_ins[3][0] = in1;
                    best_ins[3][1] = in2;
                    best_outs[3].clear();
                    vector<int> current_outs;
                    current_outs.push_back(current_prob);
                    best_outs[3] = current_outs;
                }
                else if (conv_result[current_prob] == best_results[3]){
                    best_outs[3].push_back(current_prob);
                }
            }
        }
    }

    for (int x=0; x<4; x++){
        long double log_result = log2(best_results[x]);
        cout << best_results[x] << " -> 2^" << log_result << " for in1:in2 -> " << best_ins[x][0] << " : " << best_ins[x][1] << " ! ";
        for (int y =0; y < best_outs[x].size(); y++){
            cout << best_outs[x][y] << " ";
        }
        cout << endl;
    }


// %%%%%%%%%%%%%%%%%%%%%%%%%%%%% for 3 inputs %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
    
    // vector<long double> best_results(3,0);
    // vector<vector<int>> best_ins(3, vector<int>(3,0));

    // vector<vector<int>> best_outs(3, vector<int>());
    // for (int in1=1; in1<256; in1++){
    //     for (int in2=1; in2<256; in2++){
    //         for (int in3=1; in3<256; in3++){
    //             vector<long double> temp_conv_result = xor_convolution(DDTPower_mult2[in1], DDTPower_mult3[in2]);
    //             vector<long double> conv_result = xor_convolution(temp_conv_result, DDTPower[in3]);
    //             for (size_t current_prob=0; current_prob<conv_result.size(); current_prob++){
    //                 if (conv_result[current_prob] > best_results[0]){
    //                     best_results[0] = conv_result[current_prob];
    //                     best_ins[0][0] = in1;
    //                     best_ins[0][1] = in2;
    //                     best_ins[0][2] = in3;
    //                     best_outs[0].clear();
    //                     vector<int> current_outs;
    //                     current_outs.push_back(current_prob);
    //                     best_outs[0] = current_outs;
    //                 }
    //                 else if (conv_result[current_prob] == best_results[0]){
    //                     best_outs[0].push_back(current_prob);
    //                 }
    //             }
    //             temp_conv_result = xor_convolution(DDTPower[in1], DDTPower[in2]);
    //             conv_result = xor_convolution(temp_conv_result, DDTPower_mult2[in3]);
    //             for (size_t current_prob=0; current_prob<conv_result.size(); current_prob++){
    //                 if (conv_result[current_prob] > best_results[1]){
    //                     best_results[1] = conv_result[current_prob];
    //                     best_ins[1][0] = in1;
    //                     best_ins[1][1] = in2;
    //                     best_ins[1][2] = in3;
    //                     best_outs[1].clear();
    //                     vector<int> current_outs;
    //                     current_outs.push_back(current_prob);
    //                     best_outs[1] = current_outs;
    //                 }
    //                 else if (conv_result[current_prob] == best_results[1]){
    //                     best_outs[1].push_back(current_prob);
    //                 }
    //             }
    //             temp_conv_result = xor_convolution(DDTPower_mult3[in1], DDTPower[in2]);
    //             conv_result = xor_convolution(temp_conv_result, DDTPower[in3]);
    //             for (size_t current_prob=0; current_prob<conv_result.size(); current_prob++){
    //                 if (conv_result[current_prob] > best_results[2]){
    //                     best_results[2] = conv_result[current_prob];
    //                     best_ins[2][0] = in1;
    //                     best_ins[2][1] = in2;
    //                     best_ins[2][2] = in3;
    //                     best_outs[2].clear();
    //                     vector<int> current_outs;
    //                     current_outs.push_back(current_prob);
    //                     best_outs[2] = current_outs;
    //                 }
    //                 else if (conv_result[current_prob] == best_results[2]){
    //                     best_outs[2].push_back(current_prob);
    //                 }
    //             }
    //         }
    //     }
    // }

    // for (int x=0; x<3; x++){
    //     long double log_result = log2(best_results[x]);
    //     cout << best_results[x] << " -> 2^" << log_result << " for in1:in2:in3 -> " << best_ins[x][0] << " : " << best_ins[x][1] << " : " << best_ins[x][2] << " ! ";
    //     for (int y =0; y < best_outs[x].size(); y++){
    //         cout << best_outs[x][y] << " ";
    //     }
    //     cout << endl;
    // }


// %%%%%%%%%%%%%%%%%%%%%%%%%%%%% for 4 inputs %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
    
    // long double best_results = 0;

    // vector<int> best_ins(4,0);

    // vector<int> best_outs(4,0);

    // for (int in1=1; in1<256; in1++){
    //     for (int in2=1; in2<256; in2++){
    //         for (int in3=1; in3<256; in3++){
    //             for (int in4=1; in4<256; in4++){
    //                 vector<long double> temp_conv_result = xor_convolution(DDTPower_mult2[in1], DDTPower_mult3[in2]);
    //                 vector<long double> temp_2_conv_result = xor_convolution(temp_conv_result, DDTPower[in3]);
    //                 vector<long double> conv_result = xor_convolution(temp_2_conv_result, DDTPower[in4]);
    //                 for (size_t current_prob=0; current_prob<conv_result.size(); current_prob++){
    //                     if (conv_result[current_prob] > best_results){
    //                         best_results = conv_result[current_prob];
    //                         best_ins[0] = in1;
    //                         best_ins[1] = in2;
    //                         best_ins[2] = in3;
    //                         best_ins[3] = in4;
    //                         best_outs.clear();
    //                         vector<int> current_outs;
    //                         current_outs.push_back(current_prob);
    //                         best_outs = current_outs;
    //                     }
    //                     else if (conv_result[current_prob] == best_results){
    //                         best_outs.push_back(current_prob);
    //                     }
    //                 }
    //             }
    //         }
    //     }
    // }


    // long double log_result = log2(best_results);

    // cout << best_results << " -> 2^" << log_result << " for in1:in2:in3:in4 -> " << best_ins[0] << " : " << best_ins[1] << " : " << best_ins[2] << " : " << best_ins[3] << " ! ";
    // for (int y =0; y < best_outs.size(); y++){
    //     cout << best_outs[y] << " ";
    // }
    // cout << endl;
    
    return 0;
    }
