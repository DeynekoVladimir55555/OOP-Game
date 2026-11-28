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
        InputSystem input;
        Utils::Renderer* renderer;

        bool add_abil();
        bool execute_ability(const std::string name, const AbilityArgs& args);
        public:
            Human();
            ~Human();

            void init(int team_id, int visible_distance, Utils::Logger* lg, Cell2D* cell, Radar2D* radar);

            PlayerType get_player_type() override;
            bool make_turn() override;
            bool make_factory_turn(const std::vector<Factory*>& factories) override;
            std::vector<Robot*> get_units() const override;
            void set_renderer(Utils::Renderer* renderer);

            nlohmann::json serialize() const override;
            void deserialize(const nlohmann::json& j, Map2D* map) override;
    };
}
#endif