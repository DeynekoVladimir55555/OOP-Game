#include <iostream>
#include "Robot.h"
#include "../Level/Map/Cell2D.h"
#include "Abilities/BaseAbility.h"
#include "ShieldEffect.h"

namespace Game{
    Robot::Robot():hp(0),max_hp(0),energy(0),max_energy(0),
        attack(0),exp(0),level_up_exp(100),level(1),damage_buff(0){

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

    bool Robot::increase_exp(size_t exp){
        this->exp += exp;
        if (this->exp >= level_up_exp){
            level_up();
            return true;
        }
        return false;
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
        return true;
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
        IEffect* shield = find_effect("shield");
        int damage;
        if (shield){
            damage = shield->stack(-value);
        }
        else{
            damage = value;
        }
        Position2D pos = cell->get_position();
        if (hp > damage){
            set_hp(hp - damage);
            std::cout << "Hitted, pos " << pos.x + 1 << ";" << pos.y + 1 << ", hp " << hp << '\n';
        }
        else {
            std::cout << "Dead, pos "<< pos.x + 1 << ";" << pos.y + 1 << "\n";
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
        int heal_hp = hp + value;
        set_hp(heal_hp);
        if (heal_hp > max_hp){
            IEffect* shield = new ShieldEffect(heal_hp - max_hp);
            shield->apply(this);
        }

        return true;
    }

    size_t Robot::get_attack() const{
        return attack + damage_buff;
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

    const std::vector<IAbility*>& Robot::get_abilities() const{
        return abilities;
    }

    void Robot::add_ability(IAbility* abil){
        abilities.push_back(abil);
    }

    size_t Robot::get_speed() const{
        return speed;
    }

    IAbility* Robot::find_ability(const std::string name) const{
        for (IAbility* ability : abilities){
            if (ability->get_name() == name){
                return ability;
            }
        }
        return nullptr;
    }

    void Robot::regen_energy(size_t value){
        set_energy(energy + value);
    }

    bool Robot::spend_energy(size_t value){
        if (value > energy){
            std::cout << "Not enougth energy. Avaliable " << energy << " need " << value << "\n";
            return false;
        }

        set_energy(energy - value);
        return true;
    }

    void Robot::add_effect(IEffect* effect){
        effects.push_back(effect);
    }

    IEffect* Robot::find_effect(std::string name){
        for (IEffect* effect : effects){
            if (effect->get_name() == name){
                return effect;
            }
        }
        return nullptr;
    }

    void Robot::update_effects(){
        for (IEffect* effect : effects){
            effect->update();
        }

        if (duration > 0){
            duration--;
        }
        else{
            damage_buff = 0;
        }
    }

    void Robot::set_buff(int value, int duration){
        damage_buff = value;
        this->duration = duration;
    }
}