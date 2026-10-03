#ifndef TEAM_H
#define TEAM_H
#include <vector>
#include "Player.h"
#include "../../Loggers/Logger.h"

namespace Game{
    class Team{
        Utils::Logger* logger;
        std::vector<Player*> teammates;
    public:
        Team();

        void init(Utils::Logger* logger);
        void add_player(Player* player);
        bool make_turn();
    };
}
#endif