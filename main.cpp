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

int main(){
    Utils::Renderer* r = new Utils::Renderer();
    Game::Level* level = new Game::Level();
    level->init(nullptr, r);
    level->render();

    nlohmann::json j = level->serialize();

    Game::Level* new_level = new Game::Level();
    new_level->init(nullptr, r);
    new_level->deserialize(j);
    new_level->render();

    
    return 0;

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
