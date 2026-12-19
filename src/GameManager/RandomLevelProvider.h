#ifndef RANDOM_LEVEL_PROVIDER_H
#define RANDOM_LEVEL_PROVIDER_H
#include <string>
#include <nlohmann/json_fwd.hpp>

namespace Game{
    class Level;
    class Team;

    inline static const std::string ENDLESS_PROVIDER_NAME = "endless";
    inline static const std::string RANDOM_PROVIDER_NAME = "random";

    class RandomLevelProvider{
        std::string name;
        int levels_count;
        int level_index;
        int main_team;
    public:
        RandomLevelProvider(int levels_count):levels_count(levels_count), level_index(0),
                            name(levels_count < 0 ? ENDLESS_PROVIDER_NAME : RANDOM_PROVIDER_NAME){}
        
        std::string get_name() const;

        Level* next_level(Team* player);
        bool has_next_level();
        int get_main_team() const;

        nlohmann::json serialize() const;
        void deserialize(const nlohmann::json& j);
    };
}

#endif