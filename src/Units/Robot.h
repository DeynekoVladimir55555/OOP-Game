#pragma once
#include <cstddef>
#include "../../Constants.h"

namespace Game{
    class Cell2D;

    class Robot{
        size_t hp, max_hp;
        size_t energy, max_energy;
        size_t attack;
        size_t exp, level_up_exp, level;
        int team_id;
        Cell2D* cell;

        void level_up();

    public:
        Robot();

        void init(int team_id, size_t max_hp, size_t max_energy, size_t attack, Cell2D* cell);
        void set_hp(size_t hp);
        void set_max_hp(size_t max_hp);
        void set_energy(size_t energy);
        void set_max_energy(size_t max_energy);
        void increase_exp(size_t hp);
        bool move(ActionDirection direction);
    };
}