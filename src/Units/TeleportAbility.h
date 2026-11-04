#ifndef TELEPORT_ABILITY_H
#define TELEPORT_ABILITY_H
#include "BaseAbility.h"

namespace Game{
    class TeleportAbility : public BaseAbility{
    public:
        TeleportAbility() : BaseAbility("tp", 1, 10, 50){}
        bool apply(const AbilityArgs& args, bool energy_cost = true) override;
    };
}

#endif