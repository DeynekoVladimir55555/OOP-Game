#include "FarAttackAbility.h"
#include "Robot.h"
#include "Cell2D.h"

namespace Game{
    bool FarAttackAbility::apply(const AbilityArgs& args){
        auto far_args = dynamic_cast<const FarAttackArgs*>(&args);
        if (!far_args){
            return false;
        }

        Cell2D* pos = far_args->target;
        if (pos->get_status() != OCCUPATED){
            return false;
        }

        Robot* target = pos->get_unit();
        if (target->same_team(far_args->actor)){
            return false;
        }

        int damage = level * 2 + far_args->actor->get_attack();
        target->hitted(damage);
        return true;
    }
}