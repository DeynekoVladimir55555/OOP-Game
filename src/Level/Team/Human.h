#ifndef HUMAN_H
#define HUMAN_H
#include "Player.h"
#include "../../Units/Robot.h"

namespace Game{
    class Human : public Player{
        Robot* unit;
        bool is_dead;

        public:
            Human();
            ~Human();

            void init(int team_id, Utils::Logger* lg, Cell2D* cell) override;

            PlayerType get_player_type() override;
            bool make_turn() override;
    };
}
#endif