#pragma once

#include "config.h"
#include "OG.h"
#include <unordered_map>
#include "shape_utils.h"
#include <algorithm>

class Graph {
public:
    Graph() {
        ominoes[0] = og.nums[1];
        omino_ids[og.nums[1]] = 0;

        for (int i = 0; i < NUM_OMINOES; i++) {
            generated[i] = false;
        }

        build_graph(0);

        filter_by_count();
    }

    const std::vector<int>& next(int id) {
        return graph[id];
    }

    const std::vector<int>& get_all_with_count(int count) {
        return by_count[count];
    };
 
    const Shape& get(int id) {
        return ominoes[id];
    }

    int num_ominoes() {
        return omino_ids.size();
    }

private:
    void filter_by_count() {
        for (int i = 0; i < num_ominoes(); i++) {
            int count = get(i).count();

            by_count[count].push_back(i);
        }
    }

    void build_graph(int id) {
        if (generated[id]) return;

        Shape possible_new_tiles[169*50];
        int qtd_possible_new;


        generate_possible_new_tiles(ominoes[id], possible_new_tiles, &qtd_possible_new);

        for (int i = 0; i < qtd_possible_new; i++) {
            Shape nt = possible_new_tiles[i];
            int nid;

            if (omino_ids.count(nt)) {
                nid = omino_ids[nt];
            }
            else {
                nid = omino_ids.size();
                omino_ids[nt] = nid;
                ominoes[nid] = nt;
            }

            graph[id].push_back(nid);
        }

        generated[id] = true;

        for (auto next_id : graph[id]) {
            build_graph(next_id);
        }
    }

    void generate_possible_new_tiles(Shape past_tile, Shape* shape_list, int* qtd) {
        int n = past_tile.count() + 1;
        
        if (n == 17) {
            *qtd = 0;
            return;
        }

        int q = 0;

        Shape placements[169*20];
        int plac_size;

        generate_all_placements(past_tile, placements, &plac_size);

        for (int i = 0; i < plac_size; i++) {
            Shape placement = placements[i];

            if ((placement & og.nums_except[n]).any()) {
                continue;
            }
            
            int og_nums_outside = (og.nums[n] & (~placement)).count();

            if (og_nums_outside > 1) continue;

            Shape border = generate_border(placement);

            if (og_nums_outside == 1) {
                if ((border & og.nums[n]).any()) {
                    shape_list[q] = (placement | (border & og.nums[n]));
                    q++;
                }
                
                continue;
            }
            
            Shape available = border & (~og.nums_except[n]);

            for (size_t i = available._Find_first(); i < available.size(); i = available._Find_next(i)) {
                Shape tile = placement;
                tile.set(i);

                shape_list[q] = (tile);
                q++;
            }
        }

        if (q > 1) {
            std::sort(shape_list, shape_list + q, 
                [](const Shape& a, const Shape& b) {
                    for (int i = GRID_DIM*GRID_DIM - 1; i >= 0; --i) {
                        bool ai = a.test(i);
                        bool bi = b.test(i);
                        if (ai != bi) return ai < bi;
                    }
                    return false;
                }
            );

            int new_q = 1;
            for (int i = 1; i < q; i++) {
                if (!(shape_list[i] == shape_list[new_q - 1])) {
                    shape_list[new_q++] = shape_list[i];
                }
            }
            q = new_q;
        }


        *qtd = q;
    }

    const OG og;
    static const int NUM_OMINOES = 10'000'000;
    Shape ominoes[NUM_OMINOES];
    std::vector<int> graph[NUM_OMINOES];
    std::unordered_map<Shape, int> omino_ids;
    bool generated[NUM_OMINOES];
    std::vector<int> by_count[MAX_NUM+1];
};