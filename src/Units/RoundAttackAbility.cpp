#include <vector>
#include "RoundAttackAbility.h"
#include "../Level/Map/Cell2D.h"
#include "Robot.h"
#include "Radar2D.h"

namespace Game{
    bool RoundAttackAbility::apply(const AbilityArgs& args){
        auto round_args = dynamic_cast<const RoundAttackArgs*>(&args);
        if (!round_args){
            return false;
        }

        std::vector<Cell2D*> targets = round_args->radar->far_targets(round_args->actor->get_cell(), 0, level, OCCUPATED);
        size_t damage = round_args->actor->get_attack();

        for (Cell2D* pos : targets){
            Robot* unit = pos->get_unit();
            if (unit){
                if (unit->same_team(round_args->actor)){
                    continue;
                }

                unit->hitted(damage);
            }
        }
        return true;
    }
}