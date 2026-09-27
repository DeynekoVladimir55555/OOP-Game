#include "Player.h"
#include "../../Units/Robot.h"

namespace Game{
    Player::Player(){
        
    }

    Player::~Player(){
        
    }

    void Player::init(int team_id, Utils::Logger* lg){
        this->team_id = team_id;
        this->logger = lg;
        
    }
}