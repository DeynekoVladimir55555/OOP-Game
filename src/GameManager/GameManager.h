#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H
#include "IGame.h"

namespace Game{
    static const int RANDOM_LEveLS_COUNT = 3;

    class GameManager{
        static const int RANDOM_LEVEL_COUNT = 5;
        static const int ENDLESS_LEVEL_COUNT = -1;

        IGame* active_game;
        bool is_running;
        
        void clear_active_game();
        void start_new_game();
        void handle_game_result(GameStatus result);
        void load_game();
        void save_game();
        void set_difficulty();
        void set_log_level();
    public:
        GameManager():active_game(nullptr),is_running(true){}

        void run_main_menu();

    };
}

#endif