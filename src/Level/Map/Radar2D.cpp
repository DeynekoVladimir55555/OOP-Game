#include <algorithm>
#include <string>
#include "Radar2D.h"
#include "Cell2D.h"
#include "../../Units/Robot.h"
#include "../../../Constants.h"
#include "../../Loggers/LoggerSystem.h"

namespace Game{
    Radar2D::Radar2D(Map2D* map){
        this->map = map;
    }

    Radar2D::~Radar2D(){

    }

    Cell2D* Radar2D::get_cell(const Position2D& pos) const{
        return map->get_cell(pos.y, pos.x);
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

        Utils::log.info_log("Targets found: " + std::to_string(result.size()));
        return result;
    }

    std::vector<Cell2D*> Radar2D::far_targets(const Cell2D* cell, int min_dist, int max_dist, CellStatus status){
        MapSize2D size = map->get_size();
        std::vector<Cell2D*> result = std::vector<Cell2D*>();
        Position2D pos = cell->get_position();
        int ex_up = std::max(0, pos.y - max_dist);
        int ex_down = std::min(size.lines - 1, pos.y + max_dist);
        int ex_left = std::max(0, pos.x - max_dist);
        int ex_right = std::min(size.cols - 1, pos.x + max_dist);

        int in_up = std::max(0, pos.y - min_dist);
        int in_down = std::min(size.lines - 1, pos.y + min_dist);
        int in_left = std::max(0, pos.x - min_dist);
        int in_right = std::min(size.cols - 1, pos.x + min_dist);

        for (int y = ex_up; y <= ex_down; y++){
            for (int x = ex_left; x <= ex_right; x++){
                if ((y <= in_up || y >= in_down) && (x <= in_left || x >= in_right)){
                    Cell2D* pos = map->get_cell(y, x);
                    if (pos->get_status() == status && pos != cell){
                        result.push_back(pos);
                    }
                }
            }
        }

        Utils::log.info_log("Targets found: " + std::to_string(result.size()));
        return result;
    }
}