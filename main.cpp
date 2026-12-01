#include <iostream>
#include <nlohmann/json.hpp>
#include "src/Level/Level.h"
#include "src/Loggers/Logger.h"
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

int main(){

    Game::GameManager* game = new Game::GameManager;
    game->run_main_menu();

    //сделать сброс энергии и статусов
    //сделать конфиг команд
    //протестировать загрузку из сломаного файла
    //уровни сложности (доп)
    //логирование
/*
    Utils::Logger* logger = new Utils::FileLogger();
    Renderer* render = new Renderer();
    
    Level* level = new Level();
    level->init(logger, render);
    level->start();
    //level->render();*/
    std::cout << "Game Ended\n";
    return 0;
}
