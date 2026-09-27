#pragma once
#include "../../Loggers/Logger.h"

namespace Game{
    class Player{
        int team_id;
        Utils::Logger* logger;

    public:
        Player();
        virtual ~Player();

        virtual void init(int team_id, Utils::Logger* lg);
        virtual bool turn() = 0;
    };
}