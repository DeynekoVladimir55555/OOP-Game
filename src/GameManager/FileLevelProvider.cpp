#include <nlohmann/json.hpp>
#include "FileLevelProvider.h"
#include "../Level/Level.h"
#include "../Level/Team/Team.h"
#include "../Visualisation/RenderMap.h"

namespace Game{
    const std::string FileLevelProvider::NAME = FILE_LEVEL_PROVIDER_NAME;

    std::string FileLevelProvider::get_name() const{
        return NAME;
    }

    void FileLevelProvider::set_level_count(float count){
        if (count < levels.size()){
            level_count = count;
        }
    }

    bool FileLevelProvider::has_next_level(){
        return level_index < level_count - 1;
    }

    Level* FileLevelProvider::next_level(Team* player){
        Level* level = new Level;
        level->init(nullptr, new Utils::Renderer);
        return level;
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