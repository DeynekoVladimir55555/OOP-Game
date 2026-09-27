#include "Human.h"

namespace Game{
    Human::Human(){
        
    }

    Human::~Human(){
        delete unit;
    }

    void Human::init(int team_id, Utils::Logger* lg){
        Player::init(team_id, lg);
        
        unit = new Robot();
        unit->init(team_id, 10, 10, 2);
    }
}