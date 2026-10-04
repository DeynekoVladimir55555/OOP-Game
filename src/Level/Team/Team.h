#ifndef TEAM_H
#define TEAM_H
#include <vector>
#include "Player.h"
#include "Bot.h"
#include "../../Loggers/Logger.h"
#include "Factory.h"

namespace Game{
    class Team{
        Utils::Logger* logger;
        std::vector<Player*> teammates;
        std::vector<Factory*> factories;
        Bot* main_bot;
    public:
        Team();

        void init(Utils::Logger* logger);
        void add_player(Player* player);
        bool make_turn();
        void add_factory(Factory* factory);
    };
}
#endif