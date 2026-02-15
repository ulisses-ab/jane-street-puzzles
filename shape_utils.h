#pragma once

#include "config.h"
#include <iostream>
#include <vector>

void print(Shape s) {
    for (int r = 0; r < GRID_DIM; r++) {
        for (int c = 0; c < GRID_DIM; c++) {
            if (s.test(r*GRID_DIM + c)) {
                std::cout << "X ";
            }
            else { 
                std::cout << "- ";
            }
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

Shape rotate90(Shape s) {
    Shape res;

    for (int i = 0; i < GRID_DIM*GRID_DIM; i++) {
        if (!s.test(i)) continue;

        int r = i / GRID_DIM;
        int c = i % GRID_DIM;
    
        res.set(c * GRID_DIM + (GRID_DIM-1-r));
    }

    return res;
}

Shape mirror(Shape s) {
    Shape res;

    for (int i = 0; i < GRID_DIM*GRID_DIM; i++) {
        if (!s.test(i)) continue;

        int r = i / GRID_DIM;
        int c = i % GRID_DIM;
    
        res.set((GRID_DIM-1-r)*GRID_DIM + c);
    }

    return res;
}

Shape normalize(const Shape& s) {
    int min_r = GRID_DIM;
    int min_c = GRID_DIM;

    for (int r = 0; r < GRID_DIM; r++) {
        for (int c = 0; c < GRID_DIM; c++) {
            if (s[r * GRID_DIM + c]) {
                min_r = std::min(min_r, r);
                min_c = std::min(min_c, c);
            }
        }
    }

    return s >> (min_r*GRID_DIM + min_c);
}


std::vector<Shape> generate_translations(const Shape& s) {
    int min_r = GRID_DIM;
    int min_c = GRID_DIM;
    int max_r = 0;
    int max_c = 0;
    
    for (int r = 0; r < GRID_DIM; r++) {
        for (int c = 0; c < GRID_DIM; c++) {
            if (s.test(r*GRID_DIM + c)) {
                min_r = std::min(r, min_r);
                min_c = std::min(c, min_c);
                max_r = std::max(r, max_r);
                max_c = std::max(c, max_c);
            }
        }
    }

    std::vector<Shape> res;

    for (int dr = -min_r; dr < (GRID_DIM-max_r); dr++) {
        for (int dc = -min_c; dc < (GRID_DIM-max_c); dc++) {
            int offset = GRID_DIM*dr + dc;

            if (offset > 0) {
                res.push_back(s << offset);
            }
            else {
                res.push_back(s >> (-offset));
            }
        }
    }

    return res;
}

std::vector<Shape> generate_orientations(const Shape& s) {
    std::vector<Shape> orientations;

    Shape current = s;

    for (int i = 0; i < 4; i++) {
        Shape r = normalize(current);

        bool exists = false;
        for (const auto& o : orientations)
            if (o == r) exists = true;

        if (!exists)
            orientations.push_back(r);

        Shape m = normalize(mirror(r));

        exists = false;
        for (const auto& o : orientations)
            if (o == m) exists = true;

        if (!exists)
            orientations.push_back(m);

        current = rotate90(current);
    }

    return orientations;
}

std::vector<Shape> generate_all_placements(const Shape& s) {
    std::vector<Shape> res;

    for (const auto& orientation : generate_orientations(s)) {
        auto translations = generate_translations(orientation);
        res.insert(res.end(), translations.begin(), translations.end());
    }
    
    return res;
}

Shape generate_border(const Shape& s) {
    Shape left  = (s & ~mask_right_column) << 1;
    Shape right = (s & ~mask_left_column) >> 1;
    Shape up    = s << GRID_DIM;
    Shape down  = s >> GRID_DIM;

    return (left | right | up | down) & (~s);
}