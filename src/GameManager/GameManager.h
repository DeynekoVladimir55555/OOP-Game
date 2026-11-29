#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H
#include "IGame.h"

namespace Game{
    class GameManager{
        static const int RANDOM_LEVEL_COUNT = 5;
        static const int ENDLESS_LEVEL_COUNT = -1;

        IGame* active_game;
        bool is_running;
        
        void clear_active_game();
        void start_new_game();
        void handle_game_result(GameStatus result);
        void load_game();
    public:
        GameManager():active_game(nullptr),is_running(true){}

        void run_main_menu();

    };
}

#endif