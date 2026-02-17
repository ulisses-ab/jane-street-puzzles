#include "Graph.h"

struct Backtrack {
    int n;
    Shape occupied;
    int tile_id;
};

std::vector<Backtrack> stack;
Graph* g = new Graph();

int c = 0;

bool is_impossible(Shape occupied, int n) {
    for (int c = n; c <= MAX_NUM; c++) {
        bool num_possible = false;
        for (auto tile_id : g->get_all_with_count(c)) {
            if ((g->get(tile_id) & occupied).none()) {
                num_possible = true;
                break;
            }
        }
        if (!num_possible) return true;
    }

    return false;
}

bool backtrack() {
    int n = stack.back().n + 1;
    Shape occupied = stack.back().occupied;
    int past_tile_id = stack.back().tile_id;

    if (n == 6) {
        std::cout << c++ << std::endl;
    }

    if (n == MAX_NUM+1) return true;

    if (is_impossible(occupied, n)) return false;

    for (auto nt : g->next(past_tile_id)) {
        if ((g->get(nt) & occupied).any()) continue;

        stack.push_back({
            .n = n,
            .occupied = occupied | g->get(nt),
            .tile_id = nt
        });
        if (backtrack()) return true;
        stack.pop_back();
    }

    return false;
}

int main() {
    stack.push_back({
        .n = 1,
        .occupied = g->get(0),
        .tile_id = 0
    });

    bool a = backtrack();

    if (a) {
        std::cout << "F" << std::endl;
        for (auto s : stack) {
            print(g->get(s.tile_id));
        }
    }
    else {
        std::cout << "NF" << std::endl;
    }
}