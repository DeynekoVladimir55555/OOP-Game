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
        
        Radar2D* radar;
        Randomizer rand;

        bool move(Robot* unit);
        bool attack(Robot* unit, Robot* target);
        bool heal(Robot* unit, Robot* target);
        void use_ability(Robot* unit);

    public:
        Bot();
        ~Bot();

        void init(int team_id, Cell2D** cells, int count, Radar2D* radar);
        void add_unit(Robot* robot);

        PlayerType get_player_type() override;
        GameStatus make_turn() override;
        bool make_factory_turn(const std::vector<Factory*>& factories) override;
        std::vector<Robot*> get_units() const override;
        void clear_effects() override;
        void end_turn();
        void reset_energy() override;

        nlohmann::json serialize() const override;
        void deserialize(const nlohmann::json& j, Map2D* map) override;
    };
}
#endif