#ifndef MAP_GENERATOR_H
#define MAP_GENERATOR_H
#include <vector>
#include <string>
#include "Map/Map2D.h"
#include "../Randomizer.h"

namespace Game{
    struct MapGenParams{
        int difficulty;
        int fabrics_count;

        MapGenParams(int difficulty, int fabrics_count)
                    :difficulty(difficulty),fabrics_count(fabrics_count){}
    };

    struct GeneratedMap{
        Map2D* map;
        std::vector<Position2D> fabric_poses;
    };
    inline static const int PLACE_ATTEMPTS = 3;
    inline static const float BASE_CHANCE = 0.25f;
    inline static const float DIFFICULTY_COEFF = 0.35f;
    inline static const float MAX_CHANCE = 0.15f;
    inline static const float MIN_CHANCE = 0.02f;

    class MapGenerator{
        static const std::vector<std::string> allowed_effects;
        Randomizer* rand;

        void generate_cell(Cell2D* cell, int difficulty, float chance) const;
        void add_effect(Cell2D* target, float chance) const;
        std::vector<Position2D> generate_fabrics(Map2D* map, int fabrics_count) const;
        bool place_factory(Cell2D* cell) const;
    public:
        MapGenerator(Randomizer* rand);
        ~MapGenerator();
        GeneratedMap generate_map(const MapSize2D& size, const MapGenParams& params) const;
    };
}

#endif