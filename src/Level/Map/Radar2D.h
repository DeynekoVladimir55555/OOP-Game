#ifndef RADAR2D_H
#define RADAR2D_H
#include <vector>
#include "Cell2D.h"

namespace Game{
    class Radar2D{
        bool check(Cell2D* cell, int team);
    public:
        Radar2D();
        ~Radar2D();

        std::vector<Cell2D*> targets(const std::vector<Cell2D*>& cells, CellStatus status);
    };
}

#endif