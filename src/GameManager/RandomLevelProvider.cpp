#include <nlohmann/json.hpp>
#include "RandomLevelProvider.h"
#include "../Level/Level.h"

namespace Game{
    std::string RandomLevelProvider::get_name() const{
        return NAME;
    }

    Level* RandomLevelProvider::next_level(Team* player){

    }

    bool RandomLevelProvider::has_next_level(){
        return level_index < levels_count;
    }

    nlohmann::json RandomLevelProvider::serialize() const{

    }

    void RandomLevelProvider::deserialize(const nlohmann::json& j){
        
    }
}