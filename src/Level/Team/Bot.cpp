#include <vector>
#include <iostream>
#include <random>
#include <algorithm>
//#include <iostream>
#include "Bot.h"
#include "../../Units/HealAbility.h"
#include "../../Units/TeleportAbility.h"

namespace Game{
    Bot::Bot(){
        this->rand = Randomizer();
    }

    Bot::~Bot(){
        for (int i = 0; i < units.size(); i++){
            delete units[i];
        }
    }

    void Bot::init(int team_id, Utils::Logger* lg, Cell2D** cells, int count, Radar2D* radar){
        this->radar = radar;
        Player::init(team_id, 0, lg, AI);

        for (int i = 0; i < count; i++){
            Robot* unit = new Robot();
            std::vector<IAbility*> abils = std::vector<IAbility*>();
            if (rand.get_index(0, 1)){
                abils.push_back(new HealAbility);
                //std::cout << "Heal\n";
            }
            else{
                abils.push_back(new TeleportAbility);
                //std::cout << "Tp\n";
            }
            unit->init(team_id, 5, i + 2, 0, cells[i], AI, 5, abils);
            cells[i]->set_unit(unit);
            cells[i]->set_status(OCCUPATED);
            units.push_back(unit);
        }
    }

    bool Bot::make_turn(){
        //use_ability();
        std::cout << "Bot turn\n";
        return true;
        bool action = false;
        for (int i = 0; i < units.size(); i++){
            std::vector<Cell2D*> cells = {units[i]->get_cell()};
            std::vector<Cell2D*> targets = radar->targets(cells, OCCUPATED);

            std::vector<Robot*> enemies;
            std::vector<Robot*> friends;
            for (Cell2D* target : targets){
                Robot* unit = target->get_unit();
                if (unit->same_team(units[i])){
                    friends.push_back(unit);
                }
                else{
                    enemies.push_back(unit);
                }
            }

            if (enemies.size()){
                size_t index = rand.get_index(0, enemies.size() - 1);
                action |= attack(units[i], enemies.at(index));
            }
            else if (friends.size()){
                size_t index = rand.get_index(0, friends.size() - 1);
                action |= heal(units[i], friends.at(index));
            }
            else{
                action |= move(units[i]);
            }
        }
        return action;
    }

    bool Bot::make_factory_turn(const std::vector<Factory*>& factories){
        for (Factory* factory : factories){
            Robot* unit = factory->spawn();
            if (unit){
                add_unit(unit);
            }
        }
        return false;
    }

    bool Bot::move(Robot* unit){
        std::vector<Cell2D*> cells = {unit->get_cell()};
        std::vector<Cell2D*> targets = radar->targets(cells, FREE);

        if (!targets.size()){
            return false;
        }

        size_t index = rand.get_index(0, targets.size() - 1);
        ActionDirection direction = unit->get_cell()->get_direction(targets.at(index));

        if (unit->move(direction)){
                std::cout << "Bot moved\n";
            return true;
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

    PlayerType Bot::get_player_type(){
        return AI;
    }

    void Bot::add_unit(Robot* robot){
        this->units.push_back(robot);
    }

    std::vector<Robot*> Bot::get_units() const{
        return this->units;
    }

    /*void Bot::use_ability(){
        for (Robot* unit : units){
            if (unit->hp_procent() < 0.5){
                if (unit->apply_ability(0, unit)){
                    continue;
                }
                std::vector<Cell2D*> targets = radar->far_targets(unit->get_cell(), 1, 5, FREE);
                if (targets.size()){
                    unit->apply_ability(0, targets.at(rand.get_index(0, targets.size() - 1)));
                }
            }
        }
    }*/
}