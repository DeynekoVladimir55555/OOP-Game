#include <vector>
#include <iostream>
#include <random>
#include <algorithm>
#include "Bot.h"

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
        this->gen.seed(std::random_device{}());
        directions.insert(directions.end(), {UP, DOWN, RIGHT, LEFT});

        for (int i = 0; i < count; i++){
            Robot* unit = new Robot();
            unit->init(team_id, i + 10, i + 2, i + 1, cells[i], AI, 5);
            cells[i]->set_unit(unit);
            cells[i]->set_status(OCCUPATED);
            units.push_back(unit);
        }
    }

    bool Bot::make_turn(){
        bool action = false;
        for (int i = 0; i < units.size(); i++){
            Robot* target =  radar(false, units[i]->get_cell());

            if (target){
                action |= attack(units[i], target);
                continue;
            }

            target =  radar(true, units[i]->get_cell());
            
            if (target){
                action |= heal(units[i], target);
                continue;
            }

            action |= move(units[i]);
        }
        return action;
    }

    bool Bot::move(Robot* unit){
        std::shuffle(directions.begin(), directions.end(), this->gen);

        for (ActionDirection elem : directions){
            if (unit->move(elem)){
                std::cout << "Bot moved\n";
            return true;
            }
        }
        return false;
    }

    bool Bot::attack(Robot* unit, Robot* target){
        std::cout << "Bot attacked\n";
        target->hitted(unit->get_attack());
        return true;
    }

    bool Bot::heal(Robot* unit, Robot* target){
        if (target->heal(unit->get_attack())){
            std::cout << "Bot healed\n";
            return true;
        }
        else {
            return move(unit);
        }
        return false;
    }

    Robot* Bot::radar(bool friendly, Cell2D* unit_pos){
        for (ActionDirection elem : directions){
            Cell2D* pos = unit_pos->get_sibling(elem);
            if (pos && pos->get_status() == OCCUPATED){
                Robot* unit = pos->get_unit();
                if (unit_pos->get_unit()->same_team(unit) == friendly){
                    return unit;
                }
            }
        }
        return nullptr;
    }

    PlayerType Bot::get_player_type(){
        return AI;
    }

    void Bot::add_unit(Robot* robot){
        this->units.push_back(robot);
    }
}