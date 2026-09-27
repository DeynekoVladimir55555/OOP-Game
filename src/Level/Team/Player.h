#pragma once
#include "../../Loggers/Logger.h"
#include "../Map/Cell2D.h"

namespace Game{
    class Player{
        int team_id;
        Utils::Logger* logger;

    public:
        Player();
        virtual ~Player();

        virtual void init(int team_id, Utils::Logger* lg, Cell2D* cell);
        virtual bool make_turn() = 0;
    };
}