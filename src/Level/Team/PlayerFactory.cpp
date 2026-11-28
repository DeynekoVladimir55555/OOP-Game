#include "PlayerFactory.h"
#include "Human.h"
#include "Bot.h"

namespace Game{
    Player* PlayerFactory::create(PlayerType type){
        switch (type){
        case BASE:
            return nullptr;
        break;

        case HUMAN:
            return new Human();
        break;

        case AI:
            return new Bot();
        break;
        
        default:
            return nullptr;
        }
    }
}