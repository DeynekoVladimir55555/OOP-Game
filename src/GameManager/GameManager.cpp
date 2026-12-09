#include "GameManager.h"
#include "IOSystem/OutputSystem.h"
#include "IOSystem/InputSystem.h"
#include "FileLevelProvider.h"
#include "RandomLevelProvider.h"
#include "Game.h"
#include "GameFactory.h"
#include "SaveManager.h"
#include "GameContext/GameContext.h"
#include "GameContext/EasyDifficulty.h"
#include "GameContext/HardDifficulty.h"
#include "GameContext/DifficultyFactory.h"
#include "../Loggers/LoggerSystem.h"

namespace Game{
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
        input.read_menu_mode(&mode);
        switch (mode){
            case 0:
                return;
            break;

            case 1:
                clear_active_game();
                active_game = GameFactory::create(FILE_PROVIDER_NAME);
                active_game->init(-1);
            break;
            case 2:
                clear_active_game();
                active_game = GameFactory::create(RANDOM_PROVIDER_NAME);
                active_game->init(RANDOM_LEVEL_COUNT);
            break;
            case 3:
                clear_active_game();
                active_game = GameFactory::create(ENDLESS_PROVIDER_NAME);
                active_game->init(-1);
            break;
            default:
                out.print_msg("Incorrect mode");
                return;
        }
        set_difficulty();
        active_game->start_new();
        handle_game_result(active_game->run());
    }

    void GameManager::set_difficulty(){
        out.print_msg({
            "Choose difficulty:",
            "1. Easy",
            "2. Hard"
        }, "\n");

        int mode;
        input.read_menu_mode(&mode);
        switch (mode){
            case 1:
                context.set_difficulty(DifficultyFactory::create(EASY_DIFFICULTY_NAME));
            break;

            case 2:
                context.set_difficulty(DifficultyFactory::create(HARD_DIFFICULTY_NAME));
            break;
        }
    }

    void GameManager::load_game(){
        out.print_msg("Enter save name:");
        std::string name = InputSystem::read_line();
        //check

        try{
            IGame* new_game = save.load(name);
            if (!new_game){
                throw std::runtime_error("Failed to load save");
            }
            clear_active_game();
            active_game = new_game;
            handle_game_result(active_game->run());
        }
        catch (const std::runtime_error& e){
            Utils::log.err_log(e.what());
            out.print_msg("Load error ocurred");
        }
    }

    void GameManager::save_game(){
        if (!active_game){
            out.print_msg("No game, nothing to save");
        }
        out.print_msg("Enter save name:");
        std::string name = InputSystem::read_line();
        // check

        try{
            save.save(active_game, name);
        }
        catch (const std::exception& e){
            Utils::log.err_log(e.what());
            out.print_msg("Error while saving");
        }
    }

    void GameManager::handle_game_result(GameStatus result){
        switch (result){
            case EXITED:
            break;

            case VICTORY:
                out.print_msg("=== Game Won ===");
                clear_active_game();
            break;

            case DEFEAT:
                out.print_msg("=== Game Lose ===");
                clear_active_game();
            break;

            case ENDED:
            break;

            case ERROR:
                out.print_msg("Error: cannot load game");
            break;

            default:
                throw std::logic_error("Incorrect game status");
            break;
        }
    }

    void GameManager::set_log_level(){
        int log_level = Utils::LogLevels::NONE;
        bool confirm = false;

        while (!confirm){
            out.print_msg({
                "Choose log levels",
                "1. Game info",
                "2. Game errors",
                "3. Program info",
                "4. Program errors",
                "5. Clear",
                "0. Confirm"
            }, "\n");

            int mode;
            input.read_menu_mode(&mode);
            switch (mode){
                case 0:
                    Utils::log.set_log_level(log_level);
                    out.print_msg("Log levels confirmed and are set");
                    Utils::log.info_log("Log levels changed");
                    confirm = true;
                break;

                case 1:
                    log_level |= Utils::GAME_INFO;
                break;
                
                case 2:
                    log_level |= Utils::GAME_ERR;
                break;
                
                case 3:
                    log_level |= Utils::PROG_INFO;
                break;
                
                case 4:
                    log_level |= Utils::PROG_ERR;
                break;
                
                case 5:
                    log_level = Utils::LogLevels::NONE;
                break;
                
                default:
                    out.print_msg("Incorrect input");
                    continue;
                break;
            }
            out.print_msg("Confirmed input");
        }
    }

    void GameManager::run_main_menu(){
        while (is_running){
            out.print_msg("\n=== MAIN MENU ===");
            if (active_game){
                out.print_msg("1. Continue");
            }
            out.print_msg({
                "2. New Game",
                "3. Save",
                "4. Load",
                "5. Set log levels",
                "0. Exit"
            }, "\n");

            int mode;
            input.read_menu_mode(&mode);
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
                save_game();
            break;
            case 4:
                load_game();
            break;
            case 5:
                set_log_level();
            break;
            default:
            out.print_msg("Not a operation");
            break;
            }
        }
    }
}