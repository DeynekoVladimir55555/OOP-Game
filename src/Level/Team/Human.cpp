#include <string>
#include <vector>
#include <algorithm>
#include "Human.h"
#include "../../Units/IAbility.h"
#include "iostream"

namespace Game{
    Human::Human(){
        input = InputSystem();
    }

    Human::~Human(){
        delete unit;
    }

    void Human::init(int team_id, int visible_distance, Utils::Logger* lg, Cell2D* cell, Radar2D* radar){
        this->radar = radar;
        add_abil();
        cell->set_visibility(VISIBLE);
        Player::init(team_id, visible_distance, lg, HUMAN);
        is_dead = false;
        
        unit = new Robot();
        std::vector<IAbility*> abils = std::vector<IAbility*>();
        unit->init(team_id, 10, 10, 3, cell, HUMAN, 5, abils);
        cell->set_status(OCCUPATED);
    }

    bool Human::make_turn(){
        if (is_dead || unit->is_dead()){
            return false;
        }
        CommandId com = input.read_command(unit->get_cell()->get_position(), abils);
        
        bool action = false;

        while (com != MOVE || com != ATTACK){
            if (com == TELEPORT){
                teleport();
            }
            else if (com == HEAL){
                heal();
            }
            else if (com == FAR_ATTACK){
                far_hit();
            }
            else if (com == ROUND_ATTACK){
                round_hit();
            }
            com = input.read_command(unit->get_cell()->get_position(), abils);
        }
        if (com == MOVE){
            ActionDirection dir = input.get_direction();
            action |= unit->move(dir);
        }
        else if (com == ATTACK){
            ActionDirection dir = input.get_direction();
            action |= unit->act(unit->get_cell()->get_sibling(dir));
        }
        
        add_abil();
        return action;
    }

    bool Human::make_factory_turn(const std::vector<Factory*>& factories){
        return false;
    }

    PlayerType Human::get_player_type(){
        return HUMAN;
    }

    std::vector<Robot*> Human::get_units() const{
        return std::vector<Robot*>{this->unit};
    }

    void Human::add_abil(){
        CommandId new_abil = input.choose_ability(abils, lvls);
        for (int i = 0; i < abils.size(); i++){
            if (abils[i] == new_abil){
                lvls[i]++;
                return;
            }
        }
        abils.push_back(new_abil);
        lvls.push_back(1);
    }

    void Human::heal(){

    }

    void Human::teleport(){

    }

    void Human::round_hit(){

    }

    void Human::far_hit(){

    }

    int Human::abil_index(CommandId abil){
        for (int i = 0; i < abils.size(); i++){
            if (abils[i] == abil){
                return i;
            }
        }
        return -1;
    }
}