#include "Player.h"

namespace Game{
    Player::Player(){
        
    }

    Player::~Player(){
        
    }

    /*void Player::init(int team_id,  int visible_distance, Utils::Logger* lg, Cell2D* cell){
        //
    }*/

    void Player::init(int team_id, int visible_distance, Utils::Logger* lg, PlayerType type){
        this->type = type;
        this->team_id = team_id;
        this->logger = lg;
        this->visible_distance = visible_distance;
    }

    int Player::get_visible_distance() const{
        return this->visible_distance;
    }
}