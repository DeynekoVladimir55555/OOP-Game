#include <nlohmann/json.hpp>
#include "Team.h"
#include "Bot.h"
#include "../Map/Map2D.h"
#include "PlayerFactory.h"
#include "../../Loggers/LoggerSystem.h"

namespace Game{
    int Team::max_id = -1;

    Team::Team(){
        this->fog = new FogManager();
    }

    void Team::init(Map2D* map){
        dead = false;
        active_player = 0;
        turn = DEFEAT;
        id = ++max_id;
        this->fog->init(map);
    }

    void Team::add_player(Player* player){
        this->teammates.push_back(player);
        Utils::log.info_log("Team added player");
    }
    
    GameStatus Team::make_turn(){
        Utils::log.game_info_log("Team turn");
        for (int i = active_player; i < teammates.size(); i++){
            GameStatus status = teammates[i]->make_turn();
            switch (status){
                case EXITED:
                    active_player = i;
                    return EXITED;
                break;

                case PLAYING:
                    turn = PLAYING;
                break;
            }
        }
        //this->fog->refresh(this->teammates);
        if (turn == PLAYING){
            for (Player* player : teammates){
                player->make_factory_turn(factories);
            }
        }
        active_player = 0;
        GameStatus result = turn;
        if (turn == DEFEAT){
            dead = true;
        }
        turn = DEFEAT;
        return result;
    }

    void Team::refresh_fog(){
        this->fog->refresh(this->teammates);
    }

    void Team::add_factory(Factory* factory){
        this->factories.push_back(factory);
    }

    int Team::get_id() const{
        return id;
    }

    bool Team::is_dead() const{
        return dead;
    }

    Player* Team::get_player(int index){
        return teammates[index];
    }

    void Team::clear_effects(){
        for (Player* player : teammates){
            player->clear_effects();
        }
    }

    void Team::reset_energy(){
        for (Player* player : teammates){
            player->reset_energy();
        }
    }

    nlohmann::json Team::serialize() const{
        nlohmann::json j;
        j["id"] = id;
        j["active_player"] = active_player;
        j["dead"] = dead;

        j["teammates"] = nlohmann::json::array();
        for (Player* player : teammates){
            j["teammates"].push_back(player->serialize());
        }

        j["factories"] = nlohmann::json::array();
        for (Factory* factory : factories){
            j["factories"].push_back(factory->serialize());
        }
        return j;
    }

    void Team::deserialize(const nlohmann::json& j, Map2D* map, Radar2D* radar){
        id = j.at("id");
        active_player = j.at("active_player");
        dead = j.at("dead");

        for (auto player_json : j.at("teammates")){
            Player* player = PlayerFactory::create(player_json.at("type"));
            if (player){
                player->deserialize(player_json, map);
                teammates.push_back(player);
            }
        }

        for (auto factory_json : j.at("factories")){
            Factory* factory = new Factory(radar);
            factory->deserialize(factory_json, map);
            factories.push_back(factory);
        }

        init(map);
    }
}