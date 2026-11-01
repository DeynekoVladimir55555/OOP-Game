#include "Robot.h"
#include "../Level/Map/Cell2D.h"
#include "iostream"

namespace Game{
    Robot::Robot():hp(0),max_hp(0),energy(0),max_energy(0),
        attack(0),exp(0),level_up_exp(0),level(0){

        }

    Robot::Robot(Robot* robot){
        this->team_id = robot->team_id;
        this->hp = robot->hp;
        this->max_hp = robot->max_hp;
        this->energy = robot->energy;
        this->max_energy = robot->max_energy;
        this->attack = robot->attack;
        this->exp = robot->exp;
        this->level_up_exp = robot->level_up_exp;
        this->level = robot->level;
        this->speed = robot->speed;
        this->type = robot->type;
    }

    void Robot::init(int team_id, size_t max_hp, size_t max_energy, size_t attack, Cell2D* cell, PlayerType type, size_t speed, std::vector<IAbility*> abilities){
        this->abilities = abilities;
        this->speed = speed;
        this->type = type;
        if (cell){
            cell->set_unit(this);
        }
        this->cell = cell;
        this->team_id = team_id;
        set_max_hp(max_hp);
        set_max_energy(max_energy);
        this->attack = attack;

        hp = max_hp;
        energy = max_energy;
        //level_up();
    }

    int Robot::team() const{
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
        max_hp += 20;
        hp = max_hp;
        max_energy += 20;
        energy = max_energy;
        attack += 5;
        
        
    }

    bool Robot::move(ActionDirection direction, size_t speed){
        if (is_dead()){
            return false;
        }
        size_t curr_speed;
        if (speed){
            curr_speed = speed;
        }
        else {
            curr_speed = this->speed;
        }
        Cell2D* destination = cell->get_sibling(direction);
        if (!destination || destination->get_passability() > curr_speed){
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
                move(direction, curr_speed - destination->get_passability());
                return true;
            break;
            case BLOCKED:
                std::cout << "Blocked\n";
            break;
            case OCCUPATED:
                std::cout << "Robot detected\n";
            break;
            case BUILDING:
                std::cout << "Building detected\n";
            break;
        }
        return false;
    }

    bool Robot::act(Cell2D* cell) const{
        if (is_dead()){
            return false;
        }
        Robot* target = cell->get_unit();
        if (!target){
            std::cout << "No entity found.";
            return false;
        }

        if (same_team(target)){
            return target->heal(attack);
        }
        else{
            target->hitted(attack);
        }
        return true;
    }

    Cell2D* Robot::get_cell() const{
        return cell;
    }

    void Robot::hitted(size_t value){
        Position2D pos = cell->get_position();
        if (hp > value){
            set_hp(hp - value);
            std::cout << "Hitted, pos " << pos.x << ";" << pos.y << ", hp " << hp << '\n';
        }
        else {
            std::cout << "Dead, pos "<< pos.x << ";" << pos.y << "\n";
            set_hp(0);
            cell->set_status(FREE);
        }
    }

    bool Robot::same_team(Robot* other) const{
        return other->team() == team_id;
    }

    PlayerType Robot::get_type() const{
        return type;
    }

    bool Robot::heal(size_t value, bool force_heal){
        if (force_heal){
            set_hp(std::min(max_hp, hp + value));
            return true;
        }
        if (hp + value > max_hp){
            return false;
        }
        else {
            set_hp(hp + value);
            return true;
        }
    }

    size_t Robot::get_attack() const{
        return attack;
    }

    void Robot::set_cell(Cell2D* cell){
        this->cell = cell;
        cell->set_status(OCCUPATED);
        cell->set_unit(this);
    }

    void Robot::set_team(int team_id){
        this->team_id = team_id;
    }

    bool Robot::is_dead() const{
        return hp > 0 ? 0 : 1;
    }

    double Robot::hp_procent() const{
        return (double)hp / (double)max_hp;
    }

    bool Robot::apply_ability(int index, AbilityArg arg){
        if (index <= abilities.size()){
            return abilities[index]->apply(this, arg);
        }
        return false;
    }
}