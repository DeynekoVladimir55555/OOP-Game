#ifndef I_LEVEL_PROVIDER_H
#define I_LEVEL_PROVIDER_H
#include <string>
#include <nlohmann/json_fwd.hpp>

namespace Game{
    class Level;
    class Team;

    class ILevelProvider{
    public:
        virtual ~ILevelProvider() = default;
        virtual std::string get_name() const = 0;

        virtual Level* next_level(Team* player) = 0;
        virtual bool has_next_level() = 0;
        virtual int get_main_team() const = 0;

        virtual nlohmann::json serialize() const = 0;
        virtual void deserialize(const nlohmann::json& j) = 0;
    };
}

#endif