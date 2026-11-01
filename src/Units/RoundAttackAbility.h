#ifndef ROUND_ATTACK_ABILITY_H
#define ROUND_ATTACK_ABILITY_H
#include "IAbility.h"

namespace Game{
    class RoundAttackAbility : public IAbility{
        bool apply(Robot* actor, AbilityArg arg) override;
    };
}

#endif