#include "GameManager.h"
#include "IOSystem/OutputSystem.h"
#include "IOSystem/InputSystem.h"
#include "FileLevelProvider.h"
#include "RandomLevelProvider.h"
#include "Game.h"
#include "GameFactory.h"

namespace Game{
    InputSystem* in = new InputSystem;

    void GameManager::clear_active_game(){
        if (active_game){
            delete active_game;
            active_game = nullptr;
        }
    }

    void GameManager::start_new_game(){
        out.print_msg({
            "\n=== Choose mode ===",
            "1. Campaing",
            "2. Random levels",
            "3. Endless",
            "0. Back"
        }, "\n");

        int mode;
        in->read_menu_mode(&mode);
        switch (mode){
        case 0:
            return;
        break;

        case 1:
            clear_active_game();
            active_game = GameFactory::create(FILE_GAME_NAME);
            active_game->init(-1);
            active_game->start_new();
        break;
        case 2:
            clear_active_game();
            active_game = GameFactory::create(RANDOM_GAME_NAME);
            active_game->init(RANDOM_LEVEL_COUNT);
            active_game->start_new();
        break;
        case 3:
            clear_active_game();
            active_game = GameFactory::create(ENDLESS_GAME_NAME);
            active_game->init(-1);
            active_game->start_new();
        break;
        default:
            out.print_msg("Incorrect mode");
            return;
        }
        active_game->run();
    }

    void GameManager::load_game(){
        
    }

    void GameManager::handle_game_result(GameStatus result){

    }

    void GameManager::run_main_menu(){
        while (is_running){
            out.print_msg("\n=== MAIN MENU ===");
            if (active_game){
                out.print_msg("1. Continue");
            }
            out.print_msg({
                "2. New Game",
                "3. Load",
                "0. Exit"
            }, "\n");

            int mode;
            in->read_menu_mode(&mode);
            switch (mode)
            {
            case 0:
                is_running = false;
            break;
            case 1:
                if (active_game){
                    GameStatus result = active_game->run();
                    handle_game_result(result);
                }
            break;
            case 2:
                start_new_game();
            break;
            case 3:
                load_game();
            break;
            default:
            out.print_msg("Not a operation");
                break;
            }
        }
    }
}