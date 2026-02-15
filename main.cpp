#include "shape_utils.h"
#include <vector>
#include <unordered_set>
#include "OG.h"

using namespace std;

struct Backtrack {
    int n;
    Shape occupied;
    Shape tile;
};

const OG og;
std::vector<Backtrack> stack;

std::vector<Shape> generate_possible_new_tiles(Shape past_tile, int n, Shape occupied) {
    std::vector<Shape> res;

    for (const auto& placement : generate_all_placements(past_tile)) {
        if ((placement & (occupied | og.nums_except[n])).any()) {
            continue;
        }

        int og_nums_outside = (og.nums[n] & (~placement)).count();

        if (og_nums_outside > 1) continue;

        Shape border = generate_border(placement);

        if (og_nums_outside == 1) {
            if ((border & og.nums[n]).any()) {
                res.push_back(placement | (border & og.nums[n]));
            }
            
            continue;
        }

        Shape available = border & (~(occupied | og.nums_except[n]));

        for (size_t i = available._Find_first(); i < available.size(); i = available._Find_next(i)) {
            Shape tile = placement;
            tile.set(i);

            res.push_back(tile);
        }
    }

    return res;
}

Shape flood_fill(int i, int max_dist, Shape occupied) {
    Shape reachable;
    reachable.set(i);

    for (int i = 0; i < max_dist; i++) {
        reachable |= generate_border(reachable);
        reachable &= (~occupied);
    }

    return reachable;
}

bool impossible(int n, Shape occupied) {
    for (int num = n; num <= MAX_NUM; num++) {
        Shape og_nums = og.nums[num];
        for (size_t i = og_nums._Find_first(); i < og_nums.size(); i = og_nums._Find_next(i)) {
            Shape reachable = flood_fill(i, num, occupied);
            if ((og.nums[num] & (~reachable)).any()) return true;
        }
    }

    return false;
}

int c = 0;
bool backtrack() {
    int n = stack.back().n + 1;
    Shape occupied = stack.back().occupied;
    Shape past_tile = stack.back().tile;

    if (n <= (MAX_NUM-2) && impossible(n, occupied)) return false;

    if (n == 6) {
        std::cout << c++ << std::endl;
    }

    if (n > MAX_NUM) return true;

    
    auto new_tiles = generate_possible_new_tiles(past_tile, n, occupied);

    for (const auto& t : new_tiles) {
        stack.push_back({
            .n = n,
            .occupied = occupied | t,
            .tile = t
        });
        if(backtrack()) return true;
        stack.pop_back();
    }

    return false;
}

int main() {
    std::cout << sizeof(Shape) / sizeof(unsigned long long) << std::endl;

    stack.push_back({
        .n = 1,
        .occupied = og.nums[1],
        .tile = og.nums[1],
    });

    bool a = backtrack();

    if (a) {
        std::cout << "FOUND" << std::endl;

        for (auto bt : stack) {
            print(bt.tile);
        }
    }
    else {
        std::cout << "NOT FOUND" << std::endl;
    }
}