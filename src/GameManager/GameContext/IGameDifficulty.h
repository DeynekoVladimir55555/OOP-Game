#ifndef I_GAME_DIFFICULTY_H
#define I_GAME_DIFFICULTY_H
#include <string>
#include <nlohmann/json_fwd.hpp>

namespace Game{
    class IGameDifficulty{
    public:
        virtual std::string get_name() const = 0;
        virtual void init() = 0;

        virtual bool twise_ability() const = 0;
        virtual bool random_effect() const = 0;
        virtual bool save_effects() const = 0;
        virtual bool upgrade_abilities() const = 0;
        
        virtual nlohmann::json serialize() const = 0;
        virtual void deserialize(const nlohmann::json& j) = 0;
    };
}

#endif