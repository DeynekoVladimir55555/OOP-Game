#include <vector>
#include <iostream>
#include "RoundAttackAbility.h"
#include "../Level/Map/Cell2D.h"
#include "Robot.h"
#include "Radar2D.h"
#include "OverloadEffect.h"

namespace Game{
    bool RoundAttackAbility::apply(const AbilityArgs& args, bool energy_cost){
        auto round_args = dynamic_cast<const RoundAttackArgs*>(&args);
        if (!round_args){
            return false;
        }

        if (!check_apply(round_args->actor)){
            std::cout << "Overload, could not apply ability\n";
            return false;
        }

        std::vector<Cell2D*> targets = round_args->radar->far_targets(round_args->actor->get_cell(), 0, level, OCCUPATED);
        size_t damage = round_args->actor->get_attack();

        bool flag = false;
        for (Cell2D* pos : targets){
            Robot* unit = pos->get_unit();
            if (unit){
                if (unit->same_team(round_args->actor)){
                    continue;
                }

                if (energy_cost){
                    if (!(round_args->actor->spend_energy(5))){
                        return flag;
                    }
                }
                
                IEffect* overload = new OverloadEffect;
                overload->apply(unit);
                delete overload;
                unit->hitted(damage);
                flag = true;
            }
        }
        return true;
    }
}