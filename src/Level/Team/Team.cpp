#include "Team.h"
#include "Bot.h"

namespace Game{
    Team::Team(){
        this->main_bot = nullptr;
    }

    void Team::init(Utils::Logger* lg){
        this->logger = lg;
    }

    void Team::add_player(Player* player){
        this->teammates.push_back(player);
        if (!this->main_bot && player->get_player_type() == AI){
            this->main_bot = (Bot*)player;
        }
    }
    
    bool Team::make_turn(){
        bool turn = false;
        for (Player* elem : teammates){
            turn |= elem->make_turn();
        }
        if (turn){
            for (Factory* elem : this->factories){
                elem->make_turn(main_bot);
            }
        }
        return turn;
    }

    void Team::add_factory(Factory* factory){
        this->factories.push_back(factory);
    }
}