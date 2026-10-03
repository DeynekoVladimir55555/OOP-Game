#include "Robot.h"
#include "../Level/Map/Cell2D.h"
#include "iostream"

namespace Game{
    Robot::Robot():hp(0),max_hp(0),energy(0),max_energy(0),
        attack(0),exp(0),level_up_exp(0),level(0),is_dead(false){}

    void Robot::init(int team_id, size_t max_hp, size_t max_energy, size_t attack, Cell2D* cell, PlayerType type){
        this->type = type;
        cell->set_unit(this);
        this->cell = cell;
        this->team_id = team_id;
        set_max_hp(max_hp);
        set_max_energy(max_energy);
        this->attack = attack;

        hp = max_hp;
        energy = max_energy;
        level_up();
    }

    int Robot::team(){
        return team_id;
    }

    void Robot::set_hp(size_t hp){
        if (hp < max_hp){
            this->hp = hp;
        }
        else{
            this->hp = max_hp;
        }
    }

    void Robot::set_max_hp(size_t max_hp){
        this->max_hp = max_hp;
    }

    void Robot::set_energy(size_t energy){
        if (energy < max_energy){
            this->energy = energy;
        }
        else{
            this->energy = max_energy;
        }
    }

    void Robot::set_max_energy(size_t max_energy){
        this->max_energy = max_energy;
    }

    void Robot::increase_exp(size_t exp){
        this->exp += exp;
        if (this->exp >= level_up_exp){
            level_up();
        }
    }

    void Robot::level_up(){
        level++;
        exp -= level_up_exp;

        level_up_exp += level * 100;
    }

    bool Robot::move(ActionDirection direction){
        if (is_dead){
            return false;
        }
        Cell2D* destination = cell->get_sibling(direction);
        if (!destination){
            //std::cout << "End of map.";
            return false;
        }

        switch (destination->get_status()){
            case FREE:
                cell->set_status(FREE);
                destination->set_unit(cell->get_unit());
                cell->set_unit(nullptr);
                cell = destination;
                cell->set_status(OCCUPATED);
                return true;
            break;
            case BLOCKED:
                std::cout << "Blocked\n";
            break;
            case OCCUPATED:
                std::cout << "Enemy detected\n";
            break;
        }
        return false;
    }

    bool Robot::act(Cell2D* cell){
        if (is_dead){
            return false;
        }
        Robot* target = cell->get_unit();
        if (!target){
            std::cout << "No entity found.";
            return false;
        }

        target->hitted(attack);
        return true;
    }

    Cell2D* Robot::get_cell(){
        return cell;
    }

    void Robot::hitted(size_t value){
        if (hp > value){
            set_hp(hp - value);
            std::cout << "Hitted, hp " << hp << '\n';
        } else {
            cell->set_status(FREE);
            is_dead = true;
        }
    }

    bool Robot::same_team(Robot* other){
        return other->team() == team_id;
    }

    PlayerType Robot::get_type(){
        return type;
    }
}