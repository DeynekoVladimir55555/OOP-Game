#ifndef PLAYER_H
#define PLAYER_H
#include <vector>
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

        void init(int team_id, int visible_distance, Utils::Logger* lg, PlayerType type);

    public:
        Player();
        virtual ~Player();
        
        virtual PlayerType get_player_type() = 0;
        int get_visible_distance() const;
        virtual std::vector<Robot*> get_units() const = 0;
        
        virtual bool make_turn() = 0;
        virtual bool make_factory_turn(const std::vector<Factory*>& factories) = 0;
    };
}
#endif