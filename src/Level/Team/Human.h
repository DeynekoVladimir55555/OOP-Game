#ifndef HUMAN_H
#define HUMAN_H
#include "Player.h"
#include "../../GameManager/IOSystem/InputSystem.h"
#include "../../Units/Robot.h"
#include "../../Visualisation/RenderMap.h"

namespace Game{
    class Human : public Player{
        Robot* unit;
        Radar2D* radar;
        bool is_dead;

        bool add_abil();
        bool execute_ability(const std::string name, const AbilityArgs& args);
        void apply_random_effect();
        public:
            Human();
            ~Human();

            void init(int team_id, int visible_distance, Cell2D* cell, Radar2D* radar);

            PlayerType get_player_type() override;
            GameStatus make_turn() override;
            bool make_factory_turn(const std::vector<Factory*>& factories) override;
            std::vector<Robot*> get_units() const override;
            void clear_effects() override;
            void reset_energy() override;

            nlohmann::json serialize() const override;
            void deserialize(const nlohmann::json& j, Map2D* map) override;
    };
}
#endif