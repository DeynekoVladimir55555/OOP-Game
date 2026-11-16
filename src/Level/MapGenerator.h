#ifndef MAP_GENERATOR_H
#define MAP_GENERATOR_H
#include <vector>
#include <string>
#include "Map2D.h"
#include "Randomizer.h"

namespace Game{
    struct MapGenParams{
        int difficulty;
        int enemy_count;
        int fabrics_count;
        float blocked_cells;

        MapGenParams(int difficulty, int enemy_count, int fabrics_count, float blocked_cells)
                    :difficulty(difficulty),enemy_count(enemy_count),fabrics_count(fabrics_count),
                    blocked_cells(blocked_cells){}
    };

    class MapGenerator{
        static const std::vector<std::string> allowed_effects;
        Randomizer* rand;

        void generate_cell(Cell2D* cell) const;
        bool add_effect(Cell2D* target, float chance) const;
    public:
        MapGenerator(Randomizer* rand);
        ~MapGenerator();
        Map2D* generate_map(const MapSize2D& size, const MapGenParams& params) const;
    };
}

#endif