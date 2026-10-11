#ifndef HUMAN_H
#define HUMAN_H
#include "Player.h"
#include "../../Units/Robot.h"

namespace Game{
    class Human : public Player{
        Robot* unit;
        bool is_dead;
        int visible_distance;

        public:
            Human();
            ~Human();

            void init(int team_id, int visible_distance, Utils::Logger* lg, Cell2D* cell);

            PlayerType get_player_type() override;
            bool make_turn() override;
            bool make_factory_turn(const std::vector<Factory*>& factories) override;
            std::vector<Robot*> get_units() const override;
    };
}
#endif