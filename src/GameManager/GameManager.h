#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H
#include "IGame.h"

namespace Game{
    class GameManager{
        IGame* active_game;
        bool is_running;
        
        void clear_active_game();
        void start_new_game();
        void handle_game_result(GameStatus result);
        void load_game();
    public:
        GameManager():active_game(nullptr),is_running(true){}

        void runMainMenu();

    };
}

#endif