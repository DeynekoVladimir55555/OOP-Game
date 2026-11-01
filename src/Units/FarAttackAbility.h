#ifndef FAR_ATTACK_ABILITY_H
#define FAR_ATTACK_ABILITY_H
#include "IAbility.h"

namespace Game{
    class FarAttackAbility : public IAbility{
        bool apply(Robot* actor, AbilityArg arg) override;
    };
}

#endif