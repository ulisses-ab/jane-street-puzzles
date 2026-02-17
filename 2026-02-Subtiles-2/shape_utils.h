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


void generate_translations(const Shape& s, Shape* shape_list, int* qtd) {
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

    int q = 0;

    for (int dr = -min_r; dr < (GRID_DIM-max_r); dr++) {
        for (int dc = -min_c; dc < (GRID_DIM-max_c); dc++) {
            int offset = GRID_DIM*dr + dc;

            if (offset > 0) {
                shape_list[q] = (s << offset);
                q++;
            }
            else {
                shape_list[q] = (s >> (-offset));
                q++;
            }
        }
    }

    *qtd = q;
}

void generate_orientations(const Shape& s, Shape* shape_list, int* qtd) {
    Shape current = s;

    int q = 0;

    for (int i = 0; i < 4; i++) {
        Shape r = normalize(current);

        bool exists = false;
        for (int j = 0; j < q; j++)
            if (shape_list[j] == r) exists = true;

        if (!exists) {
            shape_list[q] = (r);
            q++;
        }

        Shape m = normalize(mirror(r));

        exists = false;
        for (int j = 0; j < q; j++)
            if (shape_list[j] == m) exists = true;

        if (!exists) {
            shape_list[q] = m;
            q++;
        }
        current = rotate90(current);
    }

    *qtd = q;
}

void generate_all_placements(const Shape& s, Shape* shape_list, int* qtd) {
    Shape orientations[20];

    int or_size;
    int trans_size;
    int tot = 0;

    generate_orientations(s, orientations, &or_size);

    for (int i = 0; i < or_size; i++) {
        generate_translations(orientations[i], shape_list+tot, &trans_size);
        tot += trans_size;
    }

    *qtd = tot;
}

Shape generate_border(const Shape& s) {
    Shape left  = (s & ~mask_right_column) << 1;
    Shape right = (s & ~mask_left_column) >> 1;
    Shape up    = s << GRID_DIM;
    Shape down  = s >> GRID_DIM;

    return (left | right | up | down) & (~s);
}