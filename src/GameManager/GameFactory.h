#ifndef GAME_FACTORY_H
#define GAME_FACTORY_H
#include <string>
#include "Game.h"

namespace Game{
    static const std::string& FILE_GAME_NAME = "filegame";
    static const std::string& RANDOM_GAME_NAME = "randgame";
    static const std::string& ENDLESS_GAME_NAME = "endlessgame";
    class IGame;

    class GameFactory{
        template <typename T>
        static IGame* create_instance(){
            return new Game<T>;
        }
    public:
        static IGame* create(const std::string& name);
    };
}

#endif