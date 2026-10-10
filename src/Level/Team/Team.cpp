#include "Team.h"
#include "Bot.h"

namespace Game{
    Team::Team(){
    }

    void Team::init(Utils::Logger* lg){
        this->logger = lg;
    }

    void Team::add_player(Player* player){
        this->teammates.push_back(player);
    }
    
    bool Team::make_turn(){
        bool turn = false;
        for (Player* elem : teammates){
            turn |= elem->make_turn();
        }
        if (turn){
            for (Player* player : teammates){
                player->make_factory_turn(factories);
            }
        }
        return turn;
    }

    void Team::add_factory(Factory* factory){
        this->factories.push_back(factory);
    }
}