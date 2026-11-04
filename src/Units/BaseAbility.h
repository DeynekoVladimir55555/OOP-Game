#ifndef BASE_ABILITY_H
#define BASE_ABILITY_H
#include <string>
#include "IAbility.h"

namespace Game{
    class BaseAbility : public IAbility{
    protected:
        std::string name;
        int level;
        int max_level;
    public:
        BaseAbility(std::string name, int level, int max_level);
        virtual ~BaseAbility() = default;

        std::string get_name() const override;
        bool level_up() override;
        int get_level() const override;
        int get_max_level() const override;
        virtual bool apply(const AbilityArgs& args) = 0;
    };
}

#endif