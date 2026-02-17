#pragma once

#include <bitset>
#include <array>

const int GRID_DIM = 13;
const int MAX_NUM = 16;

const int ORIGINAL_GRID[GRID_DIM][GRID_DIM] = {
    {0,0,0,0,15,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,11,0,0,0,0,0},
    {0,15,0,5,0,0,15,0,11,0,11,0,0},
    {0,0,0,0,15,0,0,8,0,12,0,12,0},
    {0,16,0,0,0,8,0,0,0,0,6,0,0},
    {0,0,0,16,0,0,0,0,0,0,0,0,6},
    {0,0,16,0,3,0,16,0,1,0,12,0,0},
    {13,0,0,0,0,0,0,0,0,4,0,0,0},
    {0,0,7,0,0,0,0,12,0,0,0,10,0},
    {0,2,0,13,0,16,0,0,14,0,0,0,0},
    {0,0,13,0,14,0,14,0,0,14,0,10,0},
    {0,0,0,0,0,9,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,9,0,0,0,0}
};

/*int ORIGINAL_GRID[GRID_DIM][GRID_DIM] = {
    {0,6,0,3,0},
    {0,0,5,0,0},
    {4,0,0,0,5},
    {0,1,0,6,0},
    {4,0,0,0,2},
};*/

using Shape = std::bitset<GRID_DIM*GRID_DIM>;  

Shape make_left_mask() {
    Shape m;
    for (int r = 0; r < GRID_DIM; r++)
        m.set(r * GRID_DIM);
    return m;
}

Shape make_right_mask() {
    Shape m;
    for (int r = 0; r < GRID_DIM; r++)
        m.set(r * GRID_DIM + (GRID_DIM - 1));
    return m;
}

const Shape mask_left_column = make_left_mask();
const Shape mask_right_column = make_right_mask();