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
        size_t experience;

        bool check_apply(Robot* unit);
    public:
        BaseAbility(std::string name, int level, int max_level, size_t experience);
        virtual ~BaseAbility() = default;

        std::string get_name() const override;
        bool level_up() override;
        int get_level() const override;
        int get_max_level() const override;
        int get_experience() const override;
        nlohmann::json serialize() const override;
        void deserialize(const nlohmann::json& j) override;
        virtual bool apply(const AbilityArgs& args, bool energy_cost = true) override = 0;
    };
}

#endif