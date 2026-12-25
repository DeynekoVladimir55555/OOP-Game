#ifndef PLAYER_FACTORY_H
#define PLAYER_FACTORY_H
#include "../../../Constants.h"

namespace Game{
    class Player;

    class PlayerFactory{
    public:
        static Player* create(PlayerType type);
    };
}

#endif