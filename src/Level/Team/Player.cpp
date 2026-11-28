#include <nlohmann/json.hpp>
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

    NLOHMANN_JSON_SERIALIZE_ENUM(PlayerType, {
        {BASE, "BASE"},
        {HUMAN, "HUMAN"},
        {AI, "AI"}
    })

    nlohmann::json Player::serialize() const{
        nlohmann::json j;
        j["team_id"] = team_id;
        j["visible_distance"] = visible_distance;
        j["type"] = type;

        return j;
    }

    void Player::deserialize(const nlohmann::json& j){
        team_id = j.at("team_id");
        visible_distance = j.at("visible_distance");
        type = j.at("type");
    }
}