#ifndef TEAM_H
#define TEAM_H
#include <vector>
#include "Player.h"
#include "Bot.h"
#include "../../Loggers/Logger.h"
#include "Factory.h"
#include "../FogManager.h"

namespace Game{
    class Team{
        static int max_id;
        int id;
        Utils::Logger* logger;
        FogManager* fog;
        std::vector<Player*> teammates;
        std::vector<Factory*> factories;
        
    public:
        Team();

        void init(Utils::Logger* lg, Map2D* map);
        void add_player(Player* player);
        bool make_turn();
        void add_factory(Factory* factory);
        void refresh_fog();
        int get_id() const;

        nlohmann::json serialize() const;
        void deserialize(const nlohmann::json& j, Map2D* map, Radar2D* radar);
    };
}
#endif