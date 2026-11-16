#ifndef RADAR2D_H
#define RADAR2D_H
#include <vector>
#include "Map2D.h"

namespace Game{
    class Radar2D{
        Map2D* map;
    public:
        Radar2D(Map2D* map);
        ~Radar2D();

        Cell2D* get_cell(const Position2D& pos) const;
        std::vector<Cell2D*> targets(const std::vector<Cell2D*>& cells, CellStatus status);
        std::vector<Cell2D*> far_targets(const Cell2D* cell, int min_dist, int max_dist, CellStatus status);
    };
}

#endif