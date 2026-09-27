#pragma once
#include "Player.h"
#include "../../Units/Robot.h"

namespace Game{
    class Bot : public Player {
        std::vector<Robot*> units;

    public:
        Bot();
        ~Bot();

        void init(int team_id, Utils::Logger* lg, Cell2D* cell) override;
        bool make_turn() override;
    };
}