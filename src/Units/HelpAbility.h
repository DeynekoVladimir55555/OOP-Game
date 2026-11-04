#ifndef HELP_ABILITY_H
#define HELP_ABILITY_H
#include "BaseAbility.h"
#include "AbilityArgs.h"

namespace Game{
    class HelpAbility : public BaseAbility{
        bool search_apply(const HelpArgs& args);
    public:
        HelpAbility() : BaseAbility("help", 0, -1, 5){}
        bool apply(const AbilityArgs& args, bool energy_cost = true) override;
    };
}

#endif