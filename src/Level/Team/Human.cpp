#include <string>
#include <vector>
#include <iostream>
#include <algorithm>
#include "Human.h"
#include "MoveAbility.h"
#include "AttackAbility.h"
#include "HealAbility.h"
#include "TeleportAbility.h"
#include "FarAttackAbility.h"
#include "RoundAttackAbility.h"

namespace Game{
    Human::Human(){
        input = InputSystem();
    }

    Human::~Human(){
        delete unit;
    }

    void Human::init(int team_id, int visible_distance, Utils::Logger* lg, Cell2D* cell, Radar2D* radar){
        this->radar = radar;
        cell->set_visibility(VISIBLE);
        Player::init(team_id, visible_distance, lg, HUMAN);
        is_dead = false;
        
        unit = new Robot();
        std::vector<IAbility*> abils = std::vector<IAbility*>{new MoveAbility, new AttackAbility};
        unit->init(team_id, 10, 100, 3, cell, HUMAN, 2, abils);
        cell->set_status(OCCUPATED);

        add_abil();
    }

    bool Human::make_turn(){
        //while (true){add_abil();}

        if (is_dead || unit->is_dead()){
            return false;
        }

        bool action = false;
        renderer->render_map();
        while (!action){
            CommandId com = input.read_command(unit->get_cell()->get_position(), abils);
            while (com != MOVE && com != ATTACK){
                
                if (com == TELEPORT){
                    Cell2D* pos = radar->get_cell(input.get_pos());
                    action = execute_ability("tp", TeleportArgs(unit, pos));
                }
                else if (com == HEAL){
                    action = execute_ability("heal", HealArgs(unit));
                }
                else if (com == FAR_ATTACK){
                    Cell2D* pos = radar->get_cell(input.get_pos());
                    action = execute_ability("fh", FarAttackArgs(unit, pos));
                }
                else if (com == ROUND_ATTACK){
                    action = execute_ability("rh", RoundAttackArgs(unit, radar));
                }
                
                renderer->render_map();
                com = input.read_command(unit->get_cell()->get_position(), abils);
            }

            if (com == MOVE){
                ActionDirection direction = input.get_direction();
                action = execute_ability("move", MoveArgs(unit, direction));
            }
            else if (com == ATTACK){
                ActionDirection direction = input.get_direction();
                action = execute_ability("hit", AttackArgs(unit, direction));
            }
        }

        unit->regen_energy(ENERGY_REGEN);
        unit->update_effects();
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

    bool Human::add_abil(){
        bool added = false;
        while (!added){
            CommandId new_abil = input.choose_ability(unit->get_abilities());
            std::string name;
            BaseAbility* new_ability;

            switch(new_abil){
                case HEAL:
                    name = "heal";
                    new_ability = new HealAbility;
                break;
                case TELEPORT:
                    name = "tp";
                    new_ability = new TeleportAbility;
                break;
                case ROUND_ATTACK:
                    name = "rh";
                    new_ability = new RoundAttackAbility;
                break;
                case FAR_ATTACK:
                    name = "fh";
                    new_ability = new FarAttackAbility;
                break;
            }

            IAbility* ability = unit->find_ability(name);
            if (ability){
                delete new_ability;
                added =  ability->level_up();
                continue;
            }

            unit->add_ability(new_ability);
            added = true;
        }
        return true;
    }

    bool Human::execute_ability(const std::string name, const AbilityArgs& args){
        IAbility* ability =  unit->find_ability(name);
        if (ability){
            if (unit->increase_exp(ability->get_experience())){
                add_abil();
            }
            return ability->apply(args);
        }
        std::cout << "Could not run ability\n";
        return false;
    }

    int Human::abil_index(CommandId abil){
        for (int i = 0; i < abils.size(); i++){
            if (abils[i] == abil){
                return i;
            }
        }
        return -1;
    }

    void Human::set_renderer(Utils::Renderer* renderer){
        this->renderer = renderer;
    }
}