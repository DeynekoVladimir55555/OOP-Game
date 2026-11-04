#include <iostream>
#include "HealAbility.h"
#include "Robot.h"

namespace Game{
    bool HealAbility::apply(const AbilityArgs& args){
        auto heal_args = dynamic_cast<const HealArgs*>(&args);
        if (!heal_args){
            return false;
        }
        
        int value = level * 10;
        std::cout << "Healed self " << value << "\n";
        return heal_args->actor->heal(value, true);
    }
}