#ifndef ATTACK_ABILITY_H
#define ATTACK_ABILITY_H
#include "BaseAbility.h"

namespace Game{
    class AttackAbility : public BaseAbility{
        bool search(Robot* actor, Radar2D* radar);
    public:
        AttackAbility() : BaseAbility("hit", 0, -1, 5){}
        bool apply(const AbilityArgs& args, bool energy_cost = true) override;
    };
}
#endif