#include "Factory.h"


namespace Game{
    Factory::Factory(Radar2D* radar){
        this->radar = radar;
        this->rand = Randomizer();
    }

    Factory::~Factory(){

    }

    void Factory::init(Cell2D* cell, Robot* unit_prototype, int turn, int team_id){
        this->team_id = team_id;
        this->active_turn = turn;
        this->turn_count = 0;
        this->unit_prototype = unit_prototype;

        this->cells.push_back(cell);
        this->cells.push_back(cell->get_sibling(RIGHT));
        this->cells.push_back(cell->get_sibling(DOWN));
        this->cells.push_back(cell->get_sibling(RIGHT)->get_sibling(DOWN));

        for (Cell2D* cell : this->cells){
            cell->set_status(BUILDING);
        }
    }

    Robot* Factory::spawn(){
        if (!this->unit_prototype || !spawn_time()){
            return nullptr;
        }

        std::vector<Cell2D*> targets = radar->targets(this->cells, FREE);
        if (targets.size()){
            size_t index = rand.get_index(0, targets.size() - 1);        

            Robot* unit = new Robot(this->unit_prototype);
            unit->set_cell(targets.at(index));
            unit->set_team(team_id);
            return unit;
        }
        return nullptr;
    }

    bool Factory::spawn_time(){
        this->turn_count++;
        return this->turn_count % this->active_turn == 0;
    }
}