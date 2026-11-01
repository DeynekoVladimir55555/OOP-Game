#include "FarAttackAbility.h"
#include "Robot.h"

namespace Game{
    bool FarAttackAbility::apply(Robot* actor, AbilityArg arg){
        Robot** target = std::get_if<Robot*>(&arg);
        if (target){
            (*target)->hitted(10);
            return true;
        }

        return false;
    }
}