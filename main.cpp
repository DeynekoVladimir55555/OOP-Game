#include <iostream>
#include <nlohmann/json.hpp>
#include "src/Units/Robot.h"
#include "src/Level/Level.h"
#include "src/Loggers/Logger.h"
#include "src/Loggers/FileLogger.h"
#include "src/Visualisation/RenderMap.h"
#include "src/GameManager/GameManager.h"
#include "src/Units/Abilities/MoveAbility.h"
#include "src/Level/Map/OverloadEffect.h"

int main(){
    Game::Map2D* map = new Game::Map2D();
    map->init(Game::DECART, {3, 3}, true);
    
    Game::Robot* r = new Game::Robot();
    r->init(0, 1, 2, 3, map->get_cell(0, 1), Game::HUMAN, 4, {new Game::MoveAbility});
    r->add_effect(new Game::OverloadEffect);

    nlohmann::json j = r->serialize();
    std::cout << j.dump(2) << std::endl;

    delete map;
    map = new Game::Map2D();
    map->init(Game::DECART, {3, 3}, true);

    Game::Robot* new_r = new Game::Robot();
    new_r->deserialize(j, map);

    std::cout << "Unit on cell(1, 0) matches"
                << (map->get_cell(0, 1)->get_unit() == new_r ? "YES" : "NO") << std::endl;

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
