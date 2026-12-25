#ifndef RANDOM_LEVEL_PROVIDER_H
#define RANDOM_LEVEL_PROVIDER_H
#include <string>
#include "ILevelProvider.h"

namespace Game{
    inline static const std::string ENDLESS_PROVIDER_NAME = "endless";
    inline static const std::string RANDOM_PROVIDER_NAME = "random";

    class RandomLevelProvider : public ILevelProvider{
        std::string name;
        int levels_count;
        int level_index;
        int main_team;
    public:
        RandomLevelProvider(int levels_count):levels_count(levels_count), level_index(0),
                            name(levels_count < 0 ? ENDLESS_PROVIDER_NAME : RANDOM_PROVIDER_NAME){}
        
        std::string get_name() const override;

        Level* next_level(Team* player) override;
        bool has_next_level() override;
        int get_main_team() const override;

        nlohmann::json serialize() const override;
        void deserialize(const nlohmann::json& j) override;
    };
}

#endif