#include "Player.h"
#include "../../Units/Robot.h"

namespace Game{
    Player::Player(){
        
    }

    Player::~Player(){
        
    }

    void Player::init(int team_id,  int visible_distance, Utils::Logger* lg, Cell2D* cell){
        this->type = type;
        this->team_id = team_id;
        this->logger = lg;
        this->visible_distance = visible_distance;
        
    }

    void Player::init(int team_id, Utils::Logger* lg, Cell2D** cells, int count){
        
    }
}