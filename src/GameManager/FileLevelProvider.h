#ifndef FILE_LEVEL_PROVIDER_H
#define FILE_LEVEL_PROVIDER_H
#include <vector>
#include <string>
#include <nlohmann/json_fwd.hpp>

namespace Game{
    class Team;
    class Level;

    inline static const std::string FILE_PROVIDER_NAME = "file";
    const std::vector<std::string> LEVELS = {
        "test2",
        "lvl1",
        "lvl2"
    };

    class FileLevelProvider{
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
        std::string get_name() const;

        Level* next_level(Team* player);
        bool has_next_level();
        int get_main_team() const;
        nlohmann::json serialize() const;
        void deserialize(const nlohmann::json& j);
    };
}

#endif