#ifndef I_ABILITY
#define I_ABILITY
#include <string>
#include <nlohmann/json_fwd.hpp>
#include "AbilityArgs.h"

namespace Game{
    class IAbility{
    public:
        virtual ~IAbility() = default;
        virtual std::string get_name() const = 0;

        virtual bool level_up() = 0;
        virtual int get_level() const = 0;
        virtual int get_max_level() const = 0;
        virtual int get_experience() const = 0;
        virtual bool apply(const AbilityArgs& args, bool energy_cost = true) = 0;
        virtual nlohmann::json serialize() const = 0;
        virtual void deserialize(const nlohmann::json& j) = 0;
    };
}

#endif