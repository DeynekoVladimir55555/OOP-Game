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

    void Bot::init(int team_id, Utils::Logger* lg, Cell2D* cell){
        cell->set_status(OCCUPATED);
        Player::init(team_id, lg, nullptr);

        Robot* unit1 = new Robot();
        Robot* unit2 = new Robot();
        unit1->init(team_id, 15, 10, 8, nullptr);
        unit2->init(team_id, 10, 10, 5, nullptr);

        units.push_back(unit1);
        units.push_back(unit2);
    }

    bool Bot::make_turn(){
        return true;
    }
}