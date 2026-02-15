#include "Shape.h"
#include "Board.h"

constexpr int GRID_SIZE = 5;

/*std::array<std::array<int, 13>, 13> initial_grid = {{
    {0,0,0,15,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,11,0,0,0,0,0},
    {0,15,0,0,5,0,0,15,0,11,0,11,0},
    {0,0,0,0,15,0,0,3,0,12,0,12,0},
    {0,16,0,0,0,8,0,0,0,0,6,0,0},
    {0,0,0,16,0,0,0,0,0,0,0,6,0},
    {0,0,16,0,0,3,0,16,0,1,0,12,0},
    {13,0,0,0,0,0,0,0,0,4,0,0,0},
    {0,0,7,0,0,0,12,0,0,0,10,0,0},
    {0,2,0,0,13,0,16,0,0,14,0,0,0},
    {0,0,13,0,14,0,14,0,0,14,0,10,0},
    {0,0,0,0,0,9,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,9,0,0,0,0}
}};*/

std::array<std::array<int, GRID_SIZE>, GRID_SIZE> initial_grid = {{
    {0,6,0,3,0},
    {0,0,5,0,0},
    {4,0,0,0,5},
    {0,1,0,6,0},
    {4,0,0,0,2},
}};

Board<GRID_SIZE> board(initial_grid);

//std::vector<Shape> shapes{Shape{ { vec2{6, 9} } }};
std::vector<Shape> shapes{Shape{ { vec2{3, 1} } }};

std::vector<Shape> occupied;
Shape original_nums;

int cnt = 0;
const int LIM = 60000000;

bool backtrack(int n) {
    cnt++;
    if (cnt > LIM) return true;
    //std::cout << n << std::endl;
    //shapes.back().print(GRID_SIZE);

    if (n == 7) return true;

    if (n > 2) {
        std::cout << n << std::endl;
    }

    for (auto pos : board.original_nums(n).blocks) {
        for (auto block : shapes.back().blocks) {
            vec2 diff = pos - block;

            Shape shape = shapes.back().move(diff);
            Shape border = shape.border(GRID_SIZE);

            //std::cout << "CS" << std::endl;
            //shape.print(GRID_SIZE);

            if (shape.outside_of_grid(GRID_SIZE) || shape.intersects(board.original_nums_without(n)) || shape.intersects(occupied.back()))  {
                //std::cout << "DISCARDED" << std::endl;
                continue;
            }
            
            int intersection_count = shape.intersection_count(board.original_nums(n));

            if (intersection_count == board.original_nums(n).size()) {
                for (auto border_block : border.blocks) {
                    if (!occupied.back().contains(border_block) && !original_nums.contains(border_block)) {
                        shape.insert(border_block);
                        shapes.push_back(shape);
                        occupied.push_back(occupied.back());
                        occupied.back().insert(shapes.back());
                        bool ok = backtrack(n+1);
                        if (ok) {
                            return true;
                        }
                        else {
                            shapes.pop_back();
                            shape.remove(border_block);
                            occupied.pop_back();
                        }
                    }
                }
            }
            else if (intersection_count == board.original_nums(n).size() - 1) {
                for (auto og_num : board.original_nums(n).blocks) {
                    if (!shape.contains(og_num) && border.contains(og_num)) {
                        shape.insert(og_num);
                        shapes.push_back(shape);
                        occupied.push_back(occupied.back());
                        occupied.back().insert(shapes.back());
                        bool ok = backtrack(n+1);
                        if (ok) {
                            return true;
                        }
                        else {
                            shapes.pop_back();
                            shape.remove(og_num);
                            occupied.pop_back();
                        }
                    }
                }
            }
        }
    }

    return false;
}


int main() {
    occupied.push_back(shapes.back());
    original_nums = board.all_original_nums();

    for (auto a : board.original_nums(2).blocks) {
        a.print();
    }

    bool ok = backtrack(2);

    if (ok) {
        std::cout << "FOUND" << std::endl;

        for (auto s : shapes) {
            s.print(GRID_SIZE);
        }
    }
}