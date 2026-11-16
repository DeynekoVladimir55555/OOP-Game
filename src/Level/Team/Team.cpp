#include "Team.h"
#include "Bot.h"
#include "Map2D.h"

namespace Game{
    Team::Team(){
        this->fog = new FogManager();
    }

    void Team::init(Utils::Logger* lg, Map2D* map){
        this->logger = lg;
        this->fog->init(map);
    }

    void Team::add_player(Player* player){
        this->teammates.push_back(player);
    }
    
    bool Team::make_turn(){
        bool turn = false;
        for (Player* elem : teammates){
            turn |= elem->make_turn();
        }
        //this->fog->refresh(this->teammates);
        if (turn){
            for (Player* player : teammates){
                player->make_factory_turn(factories);
            }
        }
        return turn;
    }

    void Team::refresh_fog(){
        this->fog->refresh(this->teammates);
    }

    void Team::add_factory(Factory* factory){
        this->factories.push_back(factory);
    }
}