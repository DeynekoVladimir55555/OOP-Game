#ifndef BOT_H
#define BOT_H
#include "Player.h"
#include "../../Units/Robot.h"

namespace Game{
    class Bot : public Player {
        std::vector<Robot*> units;

        Robot* radar(bool friendly, int radius, Cell2D* unit_pos);
        bool move(Robot* unit);
        bool attack(Robot* unit, Robot* target);
        bool heal(Robot* unit, Robot* target);

    public:
        Bot();
        ~Bot();

        void init(int team_id, Utils::Logger* lg, Cell2D** cells, int count);

        PlayerType get_player_type() override;
        bool make_turn() override;
    };
}
#endif