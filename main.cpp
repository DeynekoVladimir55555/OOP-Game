#include <iostream>
#include <nlohmann/json.hpp>
#include "src/Level/Level.h"
#include "src/Loggers/Logger.h"
#include "src/Loggers/FileLogger.h"
#include "src/Visualisation/RenderMap.h"
#include "GameManager/GameManager.h"

int main(){


    Game::GameManager* game = new Game::GameManager;
    game->runMainMenu();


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
