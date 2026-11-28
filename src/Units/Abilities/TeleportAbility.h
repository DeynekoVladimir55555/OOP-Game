#ifndef TELEPORT_ABILITY_H
#define TELEPORT_ABILITY_H
#include "BaseAbility.h"
#include "../../Randomizer.h"

namespace Game{
    class TeleportAbility : public BaseAbility{
        Randomizer* rand;

        TeleportArgs search(Robot* actor, Radar2D* radar);
    public:
        TeleportAbility() : BaseAbility("tp", 1, 10, 50),rand(new Randomizer){}
        ~TeleportAbility(){delete rand;}
        bool apply(const AbilityArgs& args, bool energy_cost = true) override;
    };
}

#endif