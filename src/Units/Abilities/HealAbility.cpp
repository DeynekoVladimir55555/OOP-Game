#include <iostream>
#include "HealAbility.h"
#include "../Robot.h"

namespace Game{
    bool HealAbility::apply(const AbilityArgs& args, bool energy_cost){
        auto heal_args = dynamic_cast<const HealArgs*>(&args);
        if (!heal_args){
            return false;
        }

        if (!check_apply(heal_args->actor)){
            return false;
        }

        if (energy_cost){
            if (!(heal_args->actor->spend_energy(10))){
                return false;
            }
        }
        
        heal_args->actor->set_ability_used(true);
        int value = level * 10;
        std::cout << "Healed self " << value << "\n";
        return heal_args->actor->heal(value, true);
    }
}