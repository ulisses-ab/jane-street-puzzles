#pragma once

#include <iostream>

struct vec2 {
    int i, j;

    void print() {
        std::cout << i << " " << j << std::endl;
    }
};

vec2 operator+( const vec2& a, const vec2& b ) {
    return vec2{ a.i + b.i, a.j + b.j };
}

vec2 operator-( const vec2& a, const vec2& b ) {
    return vec2{ a.i - b.i, a.j - b.j };
}

bool operator<(const vec2& a, const vec2& b) {
    if (a.i != b.i)
        return a.i < b.i;
    return a.j < b.j;
}
 
bool is_safe(const vec2& a, int grid_dim) {
    return a.i >= 0 && a.j >= 0 && a.i < grid_dim && a.j < grid_dim;
}