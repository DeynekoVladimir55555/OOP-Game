#include <iostream>
#include "AttackAbility.h"
#include "Robot.h"
#include "../Level/Map/Cell2D.h"

namespace Game{
    bool AttackAbility::apply(const AbilityArgs& args, bool energy_cost){
        auto attack_args = dynamic_cast<const AttackArgs*>(&args);
        if (!attack_args){
            return false;
        }

        if (attack_args->direction == NONE){
            return false; //search
        }

        Cell2D* pos = attack_args->actor->get_cell()->get_sibling(attack_args->direction);
        if (!pos){
            std::cout << "Cell not found\n";
            return false;
        }
        Robot* target = pos->get_unit();
        if (!target){
            std::cout << "Unit not found\n";
            return false;
        }

        if (target->same_team(attack_args->actor)){
            std::cout << "Attacking friend unit";
            return false;
        }
        target->hitted(attack_args->actor->get_attack());
        return true;
    }
}