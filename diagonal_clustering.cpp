#include <iostream>
#include <fstream>
#include <cmath>
#include <string>
#include <vector>
#include <list>
#include <bits/stdc++.h>
#include <sstream>
#include <iomanip>
#include <map>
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


// %%%%%%%%%%%%%%%%%%%%%%%  Start of probbaility test for the example in Section 4.3 %%%%%%%%%%%%%%%%%%%%%%%%%

// our input diagonal (64,b9,3d,4d) or (104,185,61,77)

size_t in1_set = 104;
size_t in2_set = 185;
size_t in3_set = 61;
size_t in4_set = 77;


//First we check the probabilities of the four input bytes to give the column in q_1

vector<double> probs_4to1(256, 0);


for (size_t out1 =0; out1<127; out1++){
    size_t actual_out1 = possible_out_list[in1_set][out1];
    for (size_t out2 =0; out2<127; out2++){
        size_t actual_out2 = possible_out_list[in2_set][out2];
        for (size_t out3 =0; out3<127; out3++){
            size_t actual_out3 = possible_out_list[in3_set][out3];
            for (size_t out4 =0; out4<127; out4++){
                size_t actual_out4 = possible_out_list[in4_set][out4];

                //We need the second, third, and fourth byte of the column to be passive, i.e. 0
                size_t after_mix2 = actual_out1 ^ mult2_int[actual_out2] ^ mult3_int[actual_out3] ^ actual_out4;
                if (after_mix2 != 0){
                    continue;
                }
                size_t after_mix3 = actual_out1 ^ actual_out2 ^ mult2_int[actual_out3] ^ mult3_int[actual_out4];
                if (after_mix3 != 0){
                    continue;
                }
                size_t after_mix4 = mult3_int[actual_out1] ^ actual_out2 ^ actual_out3 ^ mult2_int[actual_out4];
                if (after_mix4 != 0){
                    continue;
                }
                size_t after_mix1 = mult2_int[actual_out1] ^ mult3_int[actual_out2] ^ actual_out3 ^ actual_out4;
                probs_4to1[after_mix1] += DDTPower[in1_set][actual_out1] * DDTPower[in2_set][actual_out2] * DDTPower[in3_set][actual_out3] * DDTPower[in4_set][actual_out4];
            }
        }
    }
}

// // The following code is to check the total probbaility of the input diagonal to give the acitivity in the column in q_1

double total_prob = 0;

vector<size_t> differences_after_4to1;

for (size_t i = 0; i < probs_4to1.size(); ++i) {
    double current = probs_4to1[i];
    if (current != 0){
        differences_after_4to1.push_back(i);
        total_prob += current;
    }
}

// Now to get the step from q_1 to q_2, we first find the probability of all 255 C0 (so after the Sbox in R_2, but before the mixcolumns)
vector<double> c0_probs_in_1to4(256, 0);

for (size_t diff_index = 0; diff_index<differences_after_4to1.size(); diff_index++){
    size_t actual_diff = differences_after_4to1[diff_index];
    double actual_prob = probs_4to1[actual_diff];

    for (size_t out =0; out<127; out++){
        size_t actual_out = possible_out_list[actual_diff][out];
            c0_probs_in_1to4[actual_out] += DDTPower[actual_diff][actual_out] * actual_prob;
    }
}

// For each C0, we get the column we get over MixColumns, and find the probbaility of getting (f8,f1,f1,bd) or (248,241,241,189) over the SB_3

vector<double> probs_per_column(256,0);

double prob_of_correct_column = 0;

// Loop over all C0
for (size_t out_val = 1; out_val < c0_probs_in_1to4.size(); out_val++){
    double out_prob = c0_probs_in_1to4[out_val];

    // //Get the A's after the MixColumns in R_2 for each C0
    size_t col_val1 = mult2_int[out_val];
    size_t col_val2 = out_val;
    size_t col_val3 = out_val;
    size_t col_val4 = mult3_int[out_val];

    // Get the probbaility that this column gives (f8,f1,f1,bd) after MixColumns
    for (size_t col_val1_possible_out = 0; col_val1_possible_out< 127; col_val1_possible_out++){
        size_t col_val1_out = possible_out_list[col_val1][col_val1_possible_out];
        if (col_val1_out != 248){
            continue;
        }
        for (size_t col_val2_possible_out = 0; col_val2_possible_out< 127; col_val2_possible_out++){
            size_t col_val2_out = possible_out_list[col_val2][col_val2_possible_out];
            if (col_val2_out != 241){
                continue;
            }
            for (size_t col_val3_possible_out = 0; col_val3_possible_out< 127; col_val3_possible_out++){
                size_t col_val3_out = possible_out_list[col_val3][col_val3_possible_out];
                if (col_val3_out != 241){
                    continue;
                }
                for (size_t col_val4_possible_out = 0; col_val4_possible_out< 127; col_val4_possible_out++){
                    size_t col_val4_out = possible_out_list[col_val4][col_val4_possible_out];
                    if (col_val4_out != 189){
                        continue;
                    }
                    prob_of_correct_column += out_prob * DDTPower[col_val1][col_val1_out] * DDTPower[col_val2][col_val2_out] * DDTPower[col_val3][col_val3_out] * DDTPower[col_val4][col_val4_out];
                }
            }
        }
    }

}

cout << "probaility of getting (f8,f1,f1,bd) = 2^" << log2(prob_of_correct_column) << endl;


    return 0;
}
