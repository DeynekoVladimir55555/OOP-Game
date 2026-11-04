#ifndef ATTACK_ABILITY_H
#define ATTACK_ABILITY_H
#include "BaseAbility.h"

namespace Game{
    class AttackAbility : public BaseAbility{
    public:
        AttackAbility() : BaseAbility("hit", 0, -1){}
        bool apply(const AbilityArgs& args) override;
    };
}
#endif