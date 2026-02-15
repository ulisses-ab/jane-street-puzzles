#pragma once

#include <vector>
#include <iostream>
#include <array>
#include "Shape.h"
#include "vec2.h"

template<int grid_dim>
struct Board {
    Board(std::array<std::array<int, grid_dim>, grid_dim>& g) : grid(g) {
        int max = 0;
        
        for (int i = 0; i < grid_dim; i++) {
            for (int j = 0; j < grid_dim; j++) {
                max = std::max(max, grid[i][j]);
            }
        }

        nums.resize(max+1);
        nums_without.resize(max+1);

        for (int i = 0; i < grid_dim; i++) {
            for (int j = 0; j < grid_dim; j++) {
                nums[grid[i][j]].insert(vec2{i, j});
            }
        }

        for (int i = 1; i < nums.size(); i++) {
            all_nums.insert(nums[i]);
        }

        for (int i = 1; i < nums.size(); i++) {
            nums_without[i] = all_nums;
            nums_without[i].remove(nums[i]);
        }
    }

    int operator[](const vec2& vec) {
        return grid[vec.i][vec.j];
    }

    void print() {
        for (int i = 0; i < grid_dim; i++) {
            for (int j = 0; j < grid_dim; j++) {
                std::cout << (*this)[vec2{i, j}] << " ";
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;
    }

    Shape& original_nums(int num) {
        return nums[num];
    }

    Shape& original_nums_without(int num) {
        return nums_without[num];
    }

    Shape& all_original_nums() {
        return all_nums;
    }

    std::vector<Shape> nums;
    std::vector<Shape> nums_without;
    Shape all_nums;

    std::array<std::array<int, grid_dim>, grid_dim> grid;
};