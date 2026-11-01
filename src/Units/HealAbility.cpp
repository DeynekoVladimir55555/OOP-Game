#include <iostream>
#include "HealAbility.h"
#include "Robot.h"
#include "../Level/Map/Cell2D.h"

namespace Game{
    bool HealAbility::apply(Robot* actor, AbilityArg arg){
        Robot** unit = std::get_if<Robot*>(&arg);
        if (unit && (*unit) == actor){
            Position2D pos = actor->get_cell()->get_position();
            actor->heal(10, true);
            std::cout << "Healed, pos " << pos.x << ";" << pos.y << "\n";
            return true;
        }

        return false;
    }
}