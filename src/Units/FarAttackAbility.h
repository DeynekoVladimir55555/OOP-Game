#ifndef FAR_ATTACK_ABILITY_H
#define FAR_ATTACK_ABILITY_H
#include "BaseAbility.h"

namespace Game{
    class FarAttackAbility : public BaseAbility{
    public:
        FarAttackAbility() : BaseAbility("fh", 1, -1, 10){}
        bool apply(const AbilityArgs& args, bool energy_cost = true) override;
    };
}

#endif