#ifndef TELEPORT_ABILITY_H
#define TELEPORT_ABILITY_H
#include "IAbility.h"

namespace Game{
    class TeleportAbility : public IAbility{
        bool apply(Robot* actor, AbilityArg arg) override;
    };
}

#endif