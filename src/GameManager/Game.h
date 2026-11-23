#ifndef GAME_H
#define GAME_H
#include <type_traits>
#include "IGame.h"
#include "ILevelProvider.h"
#include "Team.h"
#include "Human.h"
#include "Level.h"

namespace Game{
    template <typename T>
    class Game : public IGame{
        static_assert(std::is_base_of_v<ILevelProvider, T>,
            "T nust be a derived class of ILevelProvider");
        static_assert(!std::is_abstract_v<T>,
            "T must not be a abstract class");
        
        T level_provider;
        Team* main_team;
        Level* level;
        GameStatus status = PLAYING;


    public:
        void start_new() override{
            main_team = new Team;
            main_team->add_player(new Human);
            level = level_provider.next_level(main_team);
            level->start();
        }
        
        GameStatus run() override{

        }
        
    };
}

#endif