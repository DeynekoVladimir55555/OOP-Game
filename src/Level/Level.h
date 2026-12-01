#ifndef LEVEL_H
#define LEVEL_H
#include <vector>
#include "Team/Team.h"
#include "Map/Map2D.h"
#include "Team/Bot.h"
#include "Team/Human.h"
#include "../Loggers/Logger.h"
#include "../Visualisation/RenderMap.h"

namespace Game{
    class Level{
        std::vector<Team*> teams;
        Map2D* map;
        Utils::Logger* logger;
        int active_team;
        int losers;
    public:
        Level();
        ~Level();

        void init();
        GameStatus start();
        void update_map();
        void set_map(Map2D* map);
        Team* find_team(int id);
        void add_team(Team* team);

        nlohmann::json serialize() const;
        void deserialize(const nlohmann::json& j);
    };
}

#endif