#ifndef TELEPORT_ABILITY_H
#define TELEPORT_ABILITY_H
#include "BaseAbility.h"

namespace Game{
    class TeleportAbility : public BaseAbility{
    public:
        TeleportAbility() : BaseAbility("tp", 1, 10){}
        bool apply(const AbilityArgs& args) override;
    };
}

#endif