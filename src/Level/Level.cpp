#include <nlohmann/json.hpp>
#include "Level.h"
#include "../Units/Abilities/IAbility.h"
#include "Map/Radar2D.h"
#include "Map/BurningEffect.h"
#include "Map/SlownessEffect.h"
#include "Map/OverloadEffect.h"
#include "Map/ShieldEffect.h"
#include "Map/ItemAddEffect.h"

namespace Game{
    Level::Level():map(nullptr){}

    Level::~Level(){}

    void Level::init(Utils::Renderer* rd){
        renderer = rd;
        renderer->set_map(map);
    }

    void Level::start(){
        int losers;
        do {
            //render();
            for (Team* team : this->teams){
                team->refresh_fog();
            }
            
            losers = 0;
            for (int i = 0; i < teams.size(); i++){
                losers += teams[i]->make_turn() ? 0 : 1;
            }
            map->reset_visibility();
        }
        while (teams.size() - losers > 1);
        return;
    }

    void Level::set_map(Map2D* map){
        if (map){
            this->map = map;
            renderer->set_map(map);
            return;
        }
        this->map = new Map2D();
        this->map->init(DECART, MapSize2D{5, 5}, true);
        
        renderer->set_map(map);
    }

    void Level::render(){
        renderer->render_map();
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

        j["teams"] = nlohmann::json::array();
        for (Team* team : teams){
            j["teams"].push_back(team->serialize());
        }
        return j;
    }

    void Level::deserialize(const nlohmann::json& j){
        map = new Map2D();
        map->deserialize(j.at("map"));

        Radar2D* radar = new Radar2D(map);
        for (auto team_json : j.at("teams")){
            Team* team = new Team();
            team->deserialize(team_json, map, radar);
            teams.push_back(team);
        }
    }
}