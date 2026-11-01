#include "RoundAttackAbility.h"
#include "../Level/Map/Cell2D.h"

namespace Game{
    bool RoundAttackAbility::apply(Robot* actor, AbilityArg arg){
        Cell2D** pos = std::get_if<Cell2D*>(&arg);
        if (pos){
            //search targets and damage logic
            return true;
        }

        return false;
    }
}