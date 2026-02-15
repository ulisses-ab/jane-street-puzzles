#pragma once

#include "vec2.h"    
#include <set>
#include <iostream>
#include <vector>

struct Shape {
    std::set<vec2> blocks;

    void print(int grid_dim) {
        for (int i = 0; i < grid_dim; i++) {
            for (int j = 0; j < grid_dim; j++) {
                if (blocks.count(vec2{i, j})) {
                    std::cout << "X ";
                }
                else {
                    std::cout << "0 ";
                }
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;
    }

    void print_list() {
        for (auto block : blocks) {
            std::cout << block.i << " " << block.j << std::endl;
        }
    }
    
    int size() {
        return blocks.size();
    }

    bool contains(const vec2& pos) const {
        return blocks.count(pos);
    }

    bool intersects(const Shape& shape) const {
        for (const auto& block : shape.blocks) {
            if (blocks.count(block)) {
                return true;
            }
        }

        return false;
    }

    int intersection_count(const Shape& shape) const {
        int count = 0;

        for (const auto& block : shape.blocks) {
            if (blocks.count(block)) {
                count++;
            }
        }

        return count;
    }

    bool outside_of_grid(int grid_size) {
        for (const auto& block : blocks) {
            if (!is_safe(block, grid_size)) {
                return true;
            }
        }

        return false;
    }

    void insert(const vec2& pos) {
        blocks.insert(pos);
    }

    void insert(const Shape& shape) {
        for (const auto& block : shape.blocks) {
            blocks.insert(block);
        }
    }

    void remove(const vec2& pos) {
        blocks.erase(pos);
    }

    void remove(const Shape& shape) {
        for (const auto& block : shape.blocks) {
            blocks.erase(block);
        }
    }

    Shape move(const vec2& delta) const {
        Shape result;
        for ( const auto& block : blocks ) {
            result.blocks.insert( block + delta );
        }
        return result;
    }

    Shape border(int grid_size) const {
        Shape result;
        std::vector<vec2> offsets{vec2{0, 1}, vec2{0, -1}, vec2{1, 0}, vec2{-1, 0}};

        for (const auto& block : blocks) {
            for (auto diff : offsets) {
                vec2 pos = block + diff;
                if (is_safe(pos, grid_size)) {
                    result.insert(pos);
                }
            }
        }

        for (const auto& block : blocks) {
            result.blocks.erase(block);
        }

        return result;
    }

    Shape mirror() const {
        Shape result;

        for (auto block : blocks) {
            result.insert(vec2{block.i, block.j*-1});
        }

        return result;
    }

    Shape rotate_90_deg() const {
        Shape result;

        for (auto block : blocks) {
            result.insert(vec2{block.j, block.i*-1});
        }

        return result;
    }
};