#ifndef PLAYER_H
#define PLAYER_H
#include "../../Loggers/Logger.h"
#include "../Map/Cell2D.h"

namespace Game{
    class Player{
        int team_id;
        int visible_distance;
        PlayerType type;
        Utils::Logger* logger;

    public:
        Player();
        virtual ~Player();

        virtual void init(int team_id, int visible_distance, Utils::Logger* lg, Cell2D* cell);// human
        virtual void init(int team_id, Utils::Logger* lg, Cell2D** cells, int count);// bot
        
        virtual PlayerType get_player_type() = 0;
        virtual bool make_turn() = 0;
    };
}
#endif