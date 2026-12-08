#include <nlohmann/json.hpp>
#include "Level.h"
#include "../Units/Abilities/IAbility.h"
#include "Map/Radar2D.h"
#include "Map/BurningEffect.h"
#include "Map/SlownessEffect.h"
#include "Map/OverloadEffect.h"
#include "Map/ShieldEffect.h"
#include "Map/ItemAddEffect.h"
#include "../Visualisation/RenderMap.h"
#include "../Loggers/LoggerSystem.h"

namespace Game{
    Level::Level():map(nullptr){}

    Level::~Level(){}

    void Level::init(){
        losers = 0;
        active_team = 0;
    }

    GameStatus Level::start(){
        Utils::log.info_log("Level start");
        Utils::render.set_map(map);
        do {
            losers = 0;
            //render();
            for (Team* team : this->teams){
                team->refresh_fog();
            }
            
            for (int i = active_team; i < teams.size(); i++){
                GameStatus status = teams[i]->make_turn();
                switch (status){
                case EXITED:
                    active_team = i;
                    return EXITED;
                break;

                case DEFEAT:
                    losers += 1;
                break;

                default:
                    break;
                }
            }

            map->reset_visibility();
            active_team = 0;
        }
        while ((teams.size() - losers) > 1);
        return ENDED;
    }

    void Level::update_map(){
        if (map){
            Utils::render.set_map(map);
        }
    }

    void Level::set_map(Map2D* map){
        if (map){
            this->map = map;
            update_map();
        }
    }

    Team* Level::find_team(int id){
        for (Team* team : teams){
            if (team->get_id() == id){
                return team;
            }
        }
        return nullptr;
    }

    void Level::add_team(Team* team){
        if (team){
            teams.push_back(team);
        }
    }

    nlohmann::json Level::serialize() const{
        nlohmann::json j;
        j["map"] = map->serialize();
        j["active_team"] = active_team;
        j["losers"] = losers;

        j["teams"] = nlohmann::json::array();
        for (Team* team : teams){
            j["teams"].push_back(team->serialize());
        }
        return j;
    }

    void Level::deserialize(const nlohmann::json& j){
        map = new Map2D();
        map->deserialize(j.at("map"));
        active_team = j.at("active_team");
        losers = j.at("losers");

        Radar2D* radar = new Radar2D(map);
        for (auto team_json : j.at("teams")){
            Team* team = new Team();
            team->deserialize(team_json, map, radar);
            teams.push_back(team);
        }
    }
}