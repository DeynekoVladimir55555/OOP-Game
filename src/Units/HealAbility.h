#ifndef HEAL_ABILITY
#define HEAL_ABILITY
#include "BaseAbility.h"

namespace Game{
    class HealAbility : public BaseAbility{
    public:
        HealAbility() : BaseAbility("heal", 1, -1){}
        bool apply(const AbilityArgs& args) override;
    };
}

#endif