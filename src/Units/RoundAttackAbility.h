#ifndef ROUND_ATTACK_ABILITY_H
#define ROUND_ATTACK_ABILITY_H
#include "BaseAbility.h"

namespace Game{
    class RoundAttackAbility : public BaseAbility{
    public:
        RoundAttackAbility() : BaseAbility("rh", 1, 3, 20){}
        bool apply(const AbilityArgs& args, bool energy_cost = true) override;
    };
}

#endif