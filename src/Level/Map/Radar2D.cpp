#include <algorithm>
#include "Radar2D.h"
#include "../../Units/Robot.h"
#include "../../../Constants.h"

namespace Game{
    Radar2D::Radar2D(){

    }

    Radar2D::~Radar2D(){

    }

    std::vector<Cell2D*> Radar2D::targets(const std::vector<Cell2D*>& cells, CellStatus status){
        std::vector<Cell2D*> result = std::vector<Cell2D*>();
        for (Cell2D* cell : cells){
            for (ActionDirection direction : DIRECTIONS_2D){
                Cell2D* sibling = cell->get_sibling(direction);
                if (sibling && sibling->get_status() == status){
                    auto it = std::find(cells.begin(), cells.end(), sibling);
                    if (it == cells.end()){
                        result.push_back(sibling);
                    }
                }
            }
        }
        return result;
    }
}