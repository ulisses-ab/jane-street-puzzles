#pragma once

#include "config.h"
#include <vector>

struct OG {
    std::vector<Shape> nums;
    Shape all_nums;
    std::vector<Shape> nums_except;

    OG() {
        nums.resize(MAX_NUM+1);
        nums_except.resize(MAX_NUM+1);
        
        for (int r = 0; r < GRID_DIM; r++) {
            for (int c = 0; c < GRID_DIM; c++) {
                if (ORIGINAL_GRID[r][c] != 0) {
                    nums[ORIGINAL_GRID[r][c]].set(r*GRID_DIM + c);
                }
            }
        }

        for (int i = 1; i <= MAX_NUM; i++) {
            all_nums |= nums[i];
        }


        for (int i = 1; i <= MAX_NUM; i++) {
            nums_except[i] = all_nums ^ nums[i];
        }
    }
};