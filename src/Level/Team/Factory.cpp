#include "Factory.h"


namespace Game{
    Cell2D* Factory::locate_free_cell(){
        for (Cell2D* elem : this->cells){
            if (elem && elem->get_status() == FREE){
                return elem;
            }
        }
        return nullptr;
    }

    void Factory::init_cells(Cell2D* cell){
        
        if (cell->get_sibling(UP)){
            this->cells.push_back(cell->get_sibling(UP));
            if (cell->get_sibling(UP)->get_sibling(RIGHT)){
                this->cells.push_back(cell->get_sibling(UP)->get_sibling(RIGHT));
            }
        }
        if (cell->get_sibling(LEFT)){
            this->cells.push_back(cell->get_sibling(LEFT));
            if (cell->get_sibling(LEFT)->get_sibling(DOWN)){
                this->cells.push_back(cell->get_sibling(LEFT)->get_sibling(DOWN));
            }
        }
        if (cell->get_sibling(RIGHT)->get_sibling(RIGHT)){
            this->cells.push_back(cell->get_sibling(RIGHT)->get_sibling(RIGHT));
            if (cell->get_sibling(RIGHT)->get_sibling(RIGHT)->get_sibling(DOWN)){
                this->cells.push_back(cell->get_sibling(RIGHT)->get_sibling(RIGHT)->get_sibling(DOWN));
            }
        }
        if (cell->get_sibling(DOWN)->get_sibling(DOWN)){
            this->cells.push_back(cell->get_sibling(DOWN)->get_sibling(DOWN));
            if (cell->get_sibling(DOWN)->get_sibling(DOWN)->get_sibling(RIGHT)){
                this->cells.push_back(cell->get_sibling(DOWN)->get_sibling(DOWN)->get_sibling(RIGHT));
            }
        }

    }

    Factory::Factory(){

    }

    Factory::~Factory(){

    }

    void Factory::init(Cell2D* cell, Robot* unit_prototype, int turn, int team_id){
        init_cells(cell);
        this->team_id = team_id;
        this->active_turn = turn;
        this->turn_count = 0;
        this->unit_prototype = unit_prototype;

        cell->set_status(BUILDING);
        cell->get_sibling(DOWN)->set_status(BUILDING);
        cell->get_sibling(RIGHT)->set_status(BUILDING);
        cell->get_sibling(DOWN)->get_sibling(RIGHT)->set_status(BUILDING);
    }

    void Factory::make_turn(Bot* bot){
        Cell2D* destination = locate_free_cell();
        if (!destination || !this->unit_prototype || !turn_time()){
            return;
        }

        Robot* unit = new Robot(this->unit_prototype);
        unit->set_cell(destination);
        unit->set_team(team_id);
        bot->add_unit(unit);
    }
    bool Factory::turn_time(){
        this->turn_count++;
        return this->turn_count % this->active_turn == 0;
    }
}