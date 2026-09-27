#include "Team.h"

namespace Game{
    Team::Team(){
        
    }

    void Team::init(Utils::Logger* lg){
        logger = lg;
    }

    void Team::add_player(Player* player){
        teammates.push_back(player);
    }
    
    bool Team::make_turn(){
        bool turn = false;
        for (int i = 0; i < teammates.size(); i++){
            turn |= teammates[i]->make_turn();
        }
        return turn;
    }
}