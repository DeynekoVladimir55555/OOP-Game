#include <iostream>
#include <nlohmann/json.hpp>
#include "src/Level/Level.h"
#include "src/Loggers/FileLogger.h"
#include "src/Visualisation/RenderMap.h"
#include "src/GameManager/GameManager.h"
#include "src/Units/Abilities/MoveAbility.h"
#include "src/Level/Map/OverloadEffect.h"
#include "src/Visualisation/RenderMap.h"
#include "src/GameManager/SaveManager.h"
#include "src/GameManager/Game.h"
#include "src/GameManager/FileLevelProvider.h"
#include "src/Level/MapGenerator.h"
#include "src/Level/LevelGenerator.h"

#include "src/GameManager/IOSystem/InputSystem.h"
#include "src/Loggers/LoggerSystem.h"

int main(){
    Game::input.set_config(Game::CONFIG_NAME);
    Utils::log.err_log("ERROR");

    Game::GameManager* game = new Game::GameManager;
    game->run_main_menu();
    delete game;
    // копирование кода в сложности, вынести в общий класс
    // логирование
    // логирование настройка из меню (?)
    std::cout << "Game Ended\n";
    return 0;
}
