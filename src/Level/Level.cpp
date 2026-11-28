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

    void Level::init(Utils::Logger* lg, Utils::Renderer* rd){
        Level::set_map(nullptr);
        map->get_cell(3, 1)->add_effect(new ItemAddEffect);
        Radar2D* radar = new Radar2D(map);
        logger = lg;
        renderer = rd;

        Team* team1 = new Team();
        Team* team2 = new Team();
        team1->init(logger, this->map);
        team2->init(logger, this->map);

        Human* human = new Human();
        human->init(0, 5, logger, map->get_cell(3, 1), radar);
        human->set_renderer(renderer);
        team1->add_player(human);

        Bot* bot = new Bot();
        Cell2D** cells = new Cell2D*[2];
        for (int i = 0; i < 2; i++){
            cells[i] = map->get_cell(i, i + 1);
        }
        
        bot->init(1, logger, cells, 2, radar);
        team2->add_player(bot);
        Factory* factory = new Factory(radar);
        Robot* unit = new Robot();
        std::vector<IAbility*> abils = std::vector<IAbility*>();
        unit->init(2, 1, 10, 2, nullptr, AI, 2, abils);
        factory->init(map->get_cell(3, 3), unit, 3, 1);
        team2->add_factory(factory);

        map->get_cell(0, 0)->set_status(BLOCKED);
        map->get_cell(2, 2)->set_status(BLOCKED);

        map->get_cell(2, 1)->add_effect(new BurningEffect(5));
        map->get_cell(3, 0)->add_effect(new ShieldEffect(5));
        map->get_cell(3, 2)->add_effect(new OverloadEffect);
        map->get_cell(4, 1)->add_effect(new SlownessEffect);
        

        teams.push_back(team1);
        teams.push_back(team2);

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
            return;
        }
        this->map = new Map2D();
        this->map->init(DECART, MapSize2D{5, 5}, true);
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