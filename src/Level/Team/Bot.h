#ifndef BOT_H
#define BOT_H
#include "Player.h"
#include "../../Units/Robot.h"
#include <random>

namespace Game{
    class Bot : public Player {
        std::vector<Robot*> units;
        std::mt19937 gen;
        std::vector<ActionDirection> directions;

        Robot* radar(bool friendly, Cell2D* unit_pos);
        bool move(Robot* unit);
        bool attack(Robot* unit, Robot* target);
        bool heal(Robot* unit, Robot* target);

    public:
        Bot();
        ~Bot();

        void init(int team_id, Utils::Logger* lg, Cell2D** cells, int count);

        PlayerType get_player_type() override;
        bool make_turn() override;
        void add_unit(Robot* robot);
    };
}
#endif