#include <vector>
#include "Bot.h"

namespace Game{
    Bot::Bot(){

    }

    Bot::~Bot(){
        for (int i = 0; i < units.size(); i++){
            delete units[i];
        }
    }

    void Bot::init(int team_id, Utils::Logger* lg){
        Player::init(team_id, lg);

        units = std::vector<Robot*>(2);
        Robot* unit1 = new Robot();
        Robot* unit2 = new Robot();
        unit1->init(team_id, 15, 10, 8);
        unit2->init(team_id, 10, 10, 5);

        units.push_back(unit1);
        units.push_back(unit2);
    }
}