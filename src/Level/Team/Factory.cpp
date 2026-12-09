#include <nlohmann/json.hpp>
#include "Factory.h"
#include "../../Loggers/LoggerSystem.h"

namespace Game{
    Factory::Factory(Radar2D* radar){
        this->radar = radar;
        this->rand = Randomizer();
    }

    Factory::~Factory(){

    }

    void Factory::init(Cell2D* cell, Robot* unit_prototype, int turn, int team_id){
        this->team_id = team_id;
        this->active_turn = turn;
        this->turn_count = 0;
        if (unit_prototype){
            this->unit_prototype = unit_prototype;
        }
        else{
            this->unit_prototype = new Robot;
            this->unit_prototype->init(-1, 50, 20, 10, nullptr, AI, 10, {});
        }
        

        this->cells.push_back(cell);
        this->cells.push_back(cell->get_sibling(RIGHT));
        this->cells.push_back(cell->get_sibling(DOWN));
        this->cells.push_back(cell->get_sibling(RIGHT)->get_sibling(DOWN));

        for (Cell2D* cell : this->cells){
            cell->set_status(BUILDING);
        }
    }

    Robot* Factory::spawn(){
        if (!this->unit_prototype || !spawn_time()){
            return nullptr;
        }

        std::vector<Cell2D*> targets = radar->targets(this->cells, FREE);
        if (targets.size()){
            size_t index = rand.get_index(0, targets.size() - 1);        

            Robot* unit = new Robot(this->unit_prototype);
            unit->set_cell(targets.at(index));
            unit->set_team(team_id);

            Utils::log.info_log("Spawn unit");
            return unit;
        }
        return nullptr;
    }

    bool Factory::spawn_time(){
        this->turn_count++;
        return this->turn_count % this->active_turn == 0;
    }

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Position2D, x, y)

    nlohmann::json Factory::serialize() const{
        nlohmann::json j;
        j["team_id"] = team_id;
        j["turn_count"] = turn_count;
        j["active_turn"] = active_turn;
        j["cell"] = cells[0]->get_position();
        j["unit"] = unit_prototype->serialize();
        return j;
    }

    void Factory::deserialize(const nlohmann::json& j, Map2D* map){
        Position2D pos = j.at("cell");
        Robot* unit = new Robot();
        unit->deserialize(j.at("unit"), nullptr);
        init(map->get_cell(pos.y, pos.x), unit, 0, 0);

        team_id = j.at("team_id");
        turn_count = j.at("turn_count");
        active_turn = j.at("active_turn");
    }
}