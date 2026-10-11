#ifndef BOT_H
#define BOT_H
#include "Player.h"
#include "Factory.h"
#include "../../Units/Robot.h"
#include "../Map/Radar2D.h"
#include "../../Randomizer.h"

namespace Game{
    class Bot : public Player {
        std::vector<Robot*> units;
        
        Radar2D radar;
        Randomizer rand;

        bool move(Robot* unit);
        bool attack(Robot* unit, Robot* target);
        bool heal(Robot* unit, Robot* target);

    public:
        Bot();
        ~Bot();

        void init(int team_id, Utils::Logger* lg, Cell2D** cells, int count);

        PlayerType get_player_type() override;
        bool make_turn() override;
        bool make_factory_turn(const std::vector<Factory*>& factories) override;
        void add_unit(Robot* robot);
        std::vector<Robot*> get_units() const override;
    };
}
#endif