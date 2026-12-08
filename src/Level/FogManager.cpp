#include <algorithm>
#include "FogManager.h"
#include "Map/Map2D.h"
#include "Map/Cell2D.h"
#include "../Loggers/LoggerSystem.h"

namespace Game{
    FogManager::FogManager(){
        this->cells = nullptr;
    }

    FogManager::~FogManager(){
        if (this->cells == nullptr){
            return;
        }
        for (int i = 0; i < this->size.lines; i++){
            delete[] cells[i];
        }
        delete[] cells;
    }

    void FogManager::init(Map2D* map){
        this->size = map->get_size();
        this->cells = new FogCell*[size.lines];
        for (int i = 0; i < size.lines; i++){
            this->cells[i] = new FogCell[size.cols];
        }

        for (int i = 0; i < this->size.lines; i++){
            for (int j = 0; j < this->size.cols; j++){
                //this->cells[i][j] = FogCell{false, map->get_cell(i, j)};
                this->cells[i][j] = FogCell{map->get_cell(i, j)};
            }
        }
    }

    void FogManager::refresh(const std::vector<Player*>& players){
        Utils::log.info_log("Refreshing fog for team");
        for (Player* player : players){
            if (player->get_player_type() == HUMAN){
                for (Robot* unit : player->get_units()){
                    fog(unit->get_cell()->get_position(), player->get_visible_distance());
                }
            }
        }
    }

    void FogManager::fog(Position2D pos, int dist){
        int start_x = std::max(pos.x - dist, 0);
        int start_y = std::max(pos.y - dist, 0);
        int end_x = std::min(pos.x + dist, this->size.cols - 1);
        int end_y = std::min(pos.y + dist, this->size.lines - 1);

        for (int i = start_y; i <= end_y; i++){
            for (int j = start_x; j <= end_x; j++){
                CellStatus status = this->cells[i][j].cell->get_status();
                if (status == BLOCKED){
                    this->cells[i][j].cell->set_visibility(PARTICULLARY);
                }
                else{
                    this->cells[i][j].cell->set_visibility(VISIBLE);
                }
                //this->cells[i][j].visible = true;
            }
        }
    }
}