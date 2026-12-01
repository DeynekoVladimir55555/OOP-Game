#ifndef HEAL_ABILITY
#define HEAL_ABILITY
#include "BaseAbility.h"

namespace Game{
    class HealAbility : public BaseAbility{
    public:
        HealAbility() : BaseAbility("heal", 1, 100, 10){}
        bool apply(const AbilityArgs& args, bool energy_cost = true) override;
    };
}

#endif