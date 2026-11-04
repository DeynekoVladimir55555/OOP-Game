#ifndef HELP_ABILITY_H
#define HELP_ABILITY_H
#include "BaseAbility.h"
#include "AbilityArgs.h"

namespace Game{
    class HelpAbility : public BaseAbility{
        bool search_apply(const HelpArgs& args);
    public:
        HelpAbility() : BaseAbility("help", 0, -1){}
        bool apply(const AbilityArgs& args) override;
    };
}

#endif