#include <nlohmann/json.hpp>
#include "RandomLevelProvider.h"
#include "../Level/Level.h"
#include "../Level/LevelGenerator.h"

namespace Game{
    std::string RandomLevelProvider::get_name() const{
        return name;
    }

    Level* RandomLevelProvider::next_level(Team* player){
        if (!has_next_level()){
            return nullptr;
        }

        level_index++;

        static LevelGenerator gen = LevelGenerator();
        LevelData level = gen.generate_level({
            2,
            player,
            level_index
        });
        main_team = level.main_team;
        return level.level;
    }

    bool RandomLevelProvider::has_next_level(){
        return levels_count < 0 || level_index < levels_count;
    }

    int RandomLevelProvider::get_main_team() const{
        return main_team;
    }

    nlohmann::json RandomLevelProvider::serialize() const{
        nlohmann::json j;
        j["name"] = name;
        j["levels"] = levels_count;
        j["level"] = level_index;

        return j;
    }

    void RandomLevelProvider::deserialize(const nlohmann::json& j){
        name = j.at("name");
        levels_count = j.at("levels");
        level_index = j.at("level");
    }
}