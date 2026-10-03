#include <vector>
#include "Bot.h"
#include <iostream>

namespace Game{
    Bot::Bot(){

    }

    Bot::~Bot(){
        for (int i = 0; i < units.size(); i++){
            delete units[i];
        }
    }

    void Bot::init(int team_id, Utils::Logger* lg, Cell2D** cells, int count){
        Player::init(team_id, lg, nullptr, AI);

        for (int i = 0; i < count; i++){
            Robot* unit = new Robot();
            unit->init(team_id, i + 10, i + 2, i, cells[i], AI);
            cells[i]->set_unit(unit);
            cells[i]->set_status(OCCUPATED);
            units.push_back(unit);
        }
    }

    bool Bot::make_turn(){
        bool action = false;
        for (int i = 0; i < units.size(); i++){
            Robot* target =  radar(false, 1, units[i]->get_cell());

            if (target){
                action |= attack(units[i], target);
                continue;
            }

            target =  radar(true, 1, units[i]->get_cell());
            
            if (!target){
                action |= move(units[i]);
                continue;
            }

            action |= heal(units[i], target);
        }
        return action;
    }

    bool Bot::move(Robot* unit){
        std::cout << "Bot moved\n";
        return true;
    }

    bool Bot::attack(Robot* unit, Robot* target){
        std::cout << "Bot attacked\n";
        return true;
    }

    bool Bot::heal(Robot* unit, Robot* target){
        std::cout << "Bot healed\n";
        return true;
    }

    Robot* Bot::radar(bool friendly, int radius, Cell2D* unit_pos){
        int count_x = radius * 2 + 1, count_y = radius * 2 + 1;
        Cell2D* start = unit_pos;
        for (int i = 0; i < radius; i++){
            if (!start->get_sibling(UP)){
                count_y--;
            } else {
                start = start->get_sibling(UP);
            }
            if (!start->get_sibling(LEFT)){
                count_x--;
            } else {
                start = start->get_sibling(LEFT);
            }
        }
        
        for (int i = 0; i < count_y; i++){
            Cell2D* curr = start;
            for (int j = 0; j < count_x; j++){
                if (curr->get_status() == OCCUPATED && curr != unit_pos){
                    bool same_team = curr->get_unit()->same_team(unit_pos->get_unit());
                    if ((friendly && same_team) || (!friendly && !same_team)){
                        return curr->get_unit();
                    }
                }
                curr = curr->get_sibling(RIGHT);
            }
            start = start->get_sibling(DOWN);
        }
        return nullptr;
    }

    PlayerType Bot::get_player_type(){
        return AI;
    }
}