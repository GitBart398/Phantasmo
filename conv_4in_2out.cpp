#include <iostream>
#include <fstream>
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>
#include <list>
#include <bits/stdc++.h>
#include <sstream>
#include <iomanip>
using namespace std;


void xor_conv_2_127(const vector<double>& vec_1_small, const vector<uint32_t>& index_1_small, const vector<double>& vec_2, const vector<uint32_t>& index_2, vector<double>& resulting_vec, vector<uint32_t>& resulting_indexes){

    uint32_t index_1_index;
    uint32_t result_index;
    double prob_1;
    double prob_2;
    double result_prob;

    for (unsigned int i = 0; i<vec_1_small.size(); i++){
        index_1_index = index_1_small[i];
        prob_1 = vec_1_small[i];
        for (unsigned int j = 0; j<vec_2.size(); j++){
            prob_2 = vec_2[j];

            result_index = index_1_index ^ index_2[j];
            result_prob = prob_1 * prob_2;

            resulting_indexes.push_back(result_index);
            resulting_vec.push_back(result_prob);
        }
    }
}

void xor_conv_1_127_and_push_back_vec(const vector<double>& vec_1_small, const vector<uint32_t>& index_1_small, const vector<double>& vec_2, const vector<uint32_t>& index_2, vector<double>& resulting_vec){

    uint32_t index_1_index;
    uint32_t result_index;
    double prob_1;
    double prob_2;
    double result_prob;

    for (unsigned int i = 0; i<vec_1_small.size(); i++){
        index_1_index = index_1_small[i];
        prob_1 = vec_1_small[i];
        for (unsigned int j = 0; j<vec_2.size(); j++){
            prob_2 = vec_2[j];

            result_index = index_1_index ^ index_2[j];
            result_prob = prob_1 * prob_2;

            resulting_vec[result_index] += result_prob;
        }
    }
}

void xor_conv_1_127_and_uint_vec(const vector<double>& vec_1_small, const vector<uint32_t>& index_1_small, const vector<double>& vec_2, vector<double>& resulting_vec){

    uint32_t index_1_index;
    uint32_t result_index;
    double prob_1;
    double prob_2;
    double result_prob;

    for (unsigned int i = 0; i<vec_1_small.size(); i++){
        index_1_index = index_1_small[i];
        prob_1 = vec_1_small[i];
        for (uint32_t j = 0; j<vec_2.size(); j++){
            prob_2 = vec_2[j];

            result_index = index_1_index ^ j;
            result_prob = prob_1 * prob_2;

            resulting_vec[result_index] += result_prob;
        }
    }
}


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

vector<double> DDTPower_a1;
vector<double> DDTPower_a2;
vector<double> DDTPower_a3;
vector<double> DDTPower_a4;

DDTPower_a1.reserve(127);
DDTPower_a2.reserve(127);
DDTPower_a3.reserve(127);
DDTPower_a4.reserve(127);

vector<uint32_t> index_a1;
vector<uint32_t> index_a2;
vector<uint32_t> index_a3;
vector<uint32_t> index_a4;

index_a1.reserve(127);
index_a2.reserve(127);
index_a3.reserve(127);
index_a4.reserve(127);

vector<double> probs_after_first_conv;
probs_after_first_conv.reserve(127*127);
vector<uint32_t> indexes_after_first_conv;
indexes_after_first_conv.reserve(127*127);

vector<double> probs_after_second_conv(256*256, 0);
vector<double> probs_after_third_conv(256*256, 0);


uint8_t actual_out;
uint8_t first_cor;
uint8_t second_cor;

long double best_results = 0;

vector<int> best_ins(4,0);

vector<int> best_outs;


for (unsigned int in1 = 1; in1<256; in1++){
    for (unsigned int out1 =0; out1<127; out1++){
        actual_out = possible_out_list[in1][out1];
        // // For the left case in Figure 25
        first_cor = mult2_int[actual_out];
        second_cor = actual_out;
        // // For the right case in Figure 25
        // first_cor = mult2_int[actual_out];
        // second_cor = actual_out;
        index_a1.push_back(first_cor << 8 | second_cor);
        DDTPower_a1.push_back(DDTPower[in1][actual_out]);
    }

    for (unsigned int in2 = 1; in2<256; in2++){
        for (unsigned int out2 =0; out2<127; out2++){
            actual_out = possible_out_list[in2][out2];
            // // For the left case in Figure 25
            first_cor = mult3_int[actual_out];
            second_cor = mult2_int[actual_out];
            // // For the right case in Figure 25
            // first_cor = mult3_int[actual_out];
            // second_cor = actual_out;
            index_a2.push_back(first_cor << 8 | second_cor);
            DDTPower_a2.push_back(DDTPower[in2][actual_out]);
        }
        for (unsigned int in3 = 1; in3<256; in3++){
            for (unsigned int out3 =0; out3<127; out3++){
                actual_out = possible_out_list[in3][out3];
                // // For the left case in Figure 25
                first_cor = actual_out;
                second_cor = mult3_int[actual_out];
                // // For the right case in Figure 25
                // first_cor = actual_out;
                // second_cor = mult2_int[actual_out];
                index_a3.push_back(first_cor << 8 | second_cor);
                DDTPower_a3.push_back(DDTPower[in3][actual_out]);
            }
            for (unsigned int in4 = 1; in4<256; in4++){
                for (unsigned int out4 =0; out4<127; out4++){
                    actual_out = possible_out_list[in4][out4];
                    // // For the left case in Figure 25
                    first_cor = actual_out;
                    second_cor = actual_out;
                    // // For the right case in Figure 25
                    // first_cor = actual_out;
                    // second_cor = mult3_int[actual_out];
                    index_a4.push_back(first_cor << 8 | second_cor);
                    DDTPower_a4.push_back(DDTPower[in4][actual_out]);
                }

                xor_conv_2_127(DDTPower_a1, index_a1, DDTPower_a2, index_a2, probs_after_first_conv, indexes_after_first_conv);
                xor_conv_1_127_and_push_back_vec(DDTPower_a3, index_a3, probs_after_first_conv, indexes_after_first_conv, probs_after_second_conv);
                xor_conv_1_127_and_uint_vec(DDTPower_a4, index_a4, probs_after_second_conv, probs_after_third_conv);
                for (size_t current_prob=0; current_prob<probs_after_third_conv.size(); current_prob++){
                    if (probs_after_third_conv[current_prob] > best_results){
                        best_results = probs_after_third_conv[current_prob];
                        best_ins[0] = in1;
                        best_ins[1] = in2;
                        best_ins[2] = in3;
                        best_ins[3] = in4;
                        best_outs.clear();
                        vector<int> current_outs;
                        current_outs.push_back(current_prob);
                        best_outs = current_outs;
                    }
                    else if (probs_after_third_conv[current_prob] == best_results){
                        best_outs.push_back(current_prob);
                    }
                }
                DDTPower_a4.clear();
                index_a4.clear();

                probs_after_first_conv.clear();
                indexes_after_first_conv.clear();
                probs_after_second_conv.clear();
                std::fill(begin(probs_after_second_conv), end(probs_after_second_conv), 0);
                std::fill(begin(probs_after_third_conv), end(probs_after_third_conv), 0);
            }
            DDTPower_a3.clear();
            index_a3.clear();
        }
        DDTPower_a2.clear();
        index_a2.clear();
    }
    DDTPower_a1.clear();
    index_a1.clear();
}

ofstream myfile;
myfile.open ("numbers_4in_2out.txt", ios::app);
long double log_result = log2(best_results);
myfile << best_results << " -> 2^" << log_result << " for in1:in2:in3:in4 -> " << best_ins[0] << " : " << best_ins[1] << " : " << best_ins[2] << " : " << best_ins[3] << " ! ";
for (int y =0; y < best_outs.size(); y++){
    myfile << best_outs[y] << " ";
}
myfile << endl;
myfile.close();

    return 0;
}
