#include <nlohmann/json.hpp>
#include "FileLevelProvider.h"
#include "SaveManager.h"
#include "../Level/Level.h"
#include "../Level/Team/Team.h"
#include "../Visualisation/RenderMap.h"
#include "IGame.h"

namespace Game{
    const std::string FileLevelProvider::NAME = FILE_LEVEL_PROVIDER_NAME;

    std::string FileLevelProvider::get_name() const{
        return NAME;
    }

    bool FileLevelProvider::has_next_level(){
        return level_index < level_count - 1;
    }

    Level* FileLevelProvider::next_level(Team* player){
        IGame* game = save.load(levels[level_index]);
        if (!game){
            return nullptr;
        }
        level_index++;
        game->get_level()->update_map();
        main_team = 0;

        return game->get_level();
    }

    int FileLevelProvider::get_main_team() const{
        return main_team;
    }

    nlohmann::json FileLevelProvider::serialize() const{
        nlohmann::json j;
        j["name"] = NAME;
        j["level_index"] = level_index;

        j["levels"] = nlohmann::json::array();
        for (std::string level : levels){
            j["levels"].push_back(level);
        }

        return j;
    }

    void FileLevelProvider::deserialize(const nlohmann::json& j){
        if (j.at("name") != NAME){
            return;
        }
        
        level_index = j.at("level_index");

        levels.clear();
        for (auto level_json : j.at("levels")){
            levels.push_back(level_json);
        }
    }
}