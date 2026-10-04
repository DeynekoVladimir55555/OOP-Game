#ifndef FACTORY_H
#define FACTORY_H
#include "../../Constants.h"
#include "../Map/Cell2D.h"
#include "Bot.h"

namespace Game{
    class Factory{
        int turn_count, active_turn, team_id;
        std::vector<Cell2D*> cells;
        Robot* unit_prototype;

        Cell2D* locate_free_cell();
        void init_cells(Cell2D* cell);
        bool turn_time();

        public:
            Factory();
            ~Factory();
            void init(Cell2D* cell, Robot* unit_prototype, int turn, int team_id);
            void make_turn(Bot* bot);
    };
}

#endif