#include <unordered_map>
#include <functional>
#include "GameFactory.h"
#include "FileLevelProvider.h"
#include "RandomLevelProvider.h"
#include "../Loggers/LoggerSystem.h"

namespace Game{
    IGame* GameFactory::create(const std::string& name){
        static const std::unordered_map<std::string, std::function<IGame*()>> games = {
            {FILE_PROVIDER_NAME, &create_instance<FileLevelProvider>},
            {RANDOM_PROVIDER_NAME, &create_instance<RandomLevelProvider>},
            {ENDLESS_PROVIDER_NAME, &create_instance<RandomLevelProvider>}
        };

        auto it = games.find(name);
        if (it != games.end()){
            Utils::log.info_log("Creating <Game> object: " + name);
            return it->second();
        }
        return nullptr;
    }
}