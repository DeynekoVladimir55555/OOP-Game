#ifndef FACTORY_H
#define FACTORY_H
#include <nlohmann/json_fwd.hpp>
#include "../../../Constants.h"
#include "../Map/Cell2D.h"
#include "../Map/Radar2D.h"
#include "../../Randomizer.h"
#include "../../Units/Robot.h"

namespace Game{
    class Factory{
        int turn_count, active_turn, team_id;
        std::vector<Cell2D*> cells;
        Robot* unit_prototype;
        Radar2D* radar;
        Randomizer rand;

        bool spawn_time();

    public:
        Factory(Radar2D* radar);
        ~Factory();

        void init(Cell2D* cell, Robot* unit_prototype, int turn, int team_id);
        Robot* spawn();

        nlohmann::json serialize() const;
        void deserialize(const nlohmann::json& j, Map2D* map);
    };
}

#endif