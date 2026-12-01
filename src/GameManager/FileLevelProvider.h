#ifndef FILE_LEVEL_PROVIDER_H
#define FILE_LEVEL_PROVIDER_H
#include <vector>
#include <string>
#include <nlohmann/json_fwd.hpp>
#include "ILevelProvider.h"

namespace Game{
    class Team;

    static const std::string FILE_LEVEL_PROVIDER_NAME = "file_provider";
    const std::vector<std::string> LEVELS = {
        "test2",
        "lvl1",
        "lvl2",
        "lvl3"
    };

    class FileLevelProvider : public ILevelProvider{
        int level_count;
        static const std::string NAME;
        std::vector<std::string> levels;
        int level_index;
        int main_team;
    public:
        FileLevelProvider(int level_count):levels(LEVELS),level_index(0),
                        level_count(level_count < 0 ? LEVELS.size() : level_count){}
        FileLevelProvider(const std::vector<std::string>& levels)
                            :levels(levels),level_index(0),level_count(levels.size()){}
        std::string get_name() const override;

        Level* next_level(Team* player) override;
        bool has_next_level() override;
        int get_main_team() const override;
        nlohmann::json serialize() const override;
        void deserialize(const nlohmann::json& j) override;
    };
}

#endif