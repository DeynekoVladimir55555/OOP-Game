#ifndef GAME_FACTORY_H
#define GAME_FACTORY_H
#include <string>
#include "Game.h"

namespace Game{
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