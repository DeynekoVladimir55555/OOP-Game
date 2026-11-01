#ifndef HEAL_ABILITY
#define HEAL_ABILITY
#include "IAbility.h"
namespace Game{
    class HealAbility : public IAbility{
    public:
        HealAbility() = default;
        bool apply(Robot* actor, AbilityArg arg) override;
    };
}
#endif