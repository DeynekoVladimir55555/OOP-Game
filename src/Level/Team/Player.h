#ifndef PLAYER_H
#define PLAYER_H
#include <vector>
#include <nlohmann/json_fwd.hpp>
#include "../../Loggers/Logger.h"
#include "../Map/Cell2D.h"
#include "Factory.h"
#include "../../Units/Robot.h"

namespace Game{
    class Player{
    protected:
        int team_id;
        int visible_distance;
        PlayerType type;
        Utils::Logger* logger;

        void init(int team_id, int visible_distance, PlayerType type);
        void deserialize(const nlohmann::json& j);

    public:
        Player();
        virtual ~Player();
        
        virtual PlayerType get_player_type() = 0;
        int get_visible_distance() const;
        virtual std::vector<Robot*> get_units() const = 0;
        virtual void clear_effects() = 0;
        virtual void reset_energy() = 0;
        
        virtual GameStatus make_turn() = 0;
        virtual bool make_factory_turn(const std::vector<Factory*>& factories) = 0;
        virtual nlohmann::json serialize() const;
        virtual void deserialize(const nlohmann::json& j, Map2D* map) = 0;
    };
}
#endif