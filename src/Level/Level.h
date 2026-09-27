#pragma once
#include <vector>
#include "Team/Team.h"
#include "Map/Map2D.h"
#include "Team/Bot.h"
#include "Team/Human.h"
#include "../Loggers/Logger.h"

namespace Game{
    class Level{
        std::vector<Team*> teams;
        Map2D* map;
        Utils::Logger* logger;
    public:
        Level();
        ~Level();

        void init(Utils::Logger* lg);
        void start();
    };
}