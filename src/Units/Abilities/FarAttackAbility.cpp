#include <iostream>
#include "FarAttackAbility.h"
#include "../Robot.h"
#include "../../Level/Map/Cell2D.h"
#include "../../Level/Map/BurningEffect.h"

namespace Game{
    bool FarAttackAbility::apply(const AbilityArgs& args, bool energy_cost){
        auto far_args = dynamic_cast<const FarAttackArgs*>(&args);
        if (!far_args){
            return false;
        }

        if (energy_cost){
            if (!(far_args->actor->spend_energy(30))){
                return false;
            }
        }

        if (!check_apply(far_args->actor)){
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
        
        IEffect* burning = new BurningEffect;
        burning->apply(target);
        int damage = level * 2 + far_args->actor->get_attack();
        target->hitted(damage);

        far_args->actor->set_ability_used(true);
        return true;
    }
}