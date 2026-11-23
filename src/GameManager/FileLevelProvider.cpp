#include "FileLevelProvider.h"
#include "Level.h"
#include "Team.h"
#include "RenderMap.h"

namespace Game{
    bool FileLevelProvider::has_next_level(){
        return level_index < levels.size() - 1;
    }

    Level* FileLevelProvider::next_level(Team* player){
        Level* level = new Level;
        level->init(nullptr, new Utils::Renderer);
        return level;
    }
}