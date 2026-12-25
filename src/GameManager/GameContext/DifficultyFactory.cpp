#include <unordered_map>
#include <functional>
#include "DifficultyFactory.h"
#include "EasyDifficulty.h"
#include "HardDifficulty.h"
#include "../../Loggers/LoggerSystem.h"

namespace Game{
    IGameDifficulty* DifficultyFactory::create(const std::string& name){
        static const std::unordered_map<std::string, std::function<IGameDifficulty*()>> difficulties = {
            {EASY_DIFFICULTY_NAME, &create_instance<EasyDifficulty>},
            {HARD_DIFFICULTY_NAME, &create_instance<HardDifficulty>}
        };

        auto it = difficulties.find(name);
        if (it != difficulties.end()){
            Utils::log.info_log("Creating <GameDifficulty> object: " + name);
            return it->second();
        }
        return nullptr;
    }
}