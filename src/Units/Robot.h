#ifndef ROBOT_H
#define ROBOT_H
#include "../../Constants.h"

namespace Game{
    class Cell2D;

    class Robot{
        bool is_dead;
        size_t hp, max_hp;
        size_t energy, max_energy;
        size_t attack;
        size_t exp, level_up_exp, level;
        size_t speed;
        int team_id;
        Cell2D* cell;
        PlayerType type;

        void level_up();

    public:
        Robot();
        Robot(Robot* robot);

        void init(int team_id, size_t max_hp, size_t max_energy, size_t attack, Cell2D* cell, PlayerType type, size_t speed);
        int team();
        bool same_team(Robot* other);
        void set_hp(size_t hp);
        void set_max_hp(size_t max_hp);
        void set_energy(size_t energy);
        void set_max_energy(size_t max_energy);
        void increase_exp(size_t hp);
        void hitted(size_t value);
        Cell2D* get_cell();
        bool move(ActionDirection direction, size_t speed = 0);
        bool act(Cell2D* cell);
        PlayerType get_type();
        bool heal(size_t value);
        size_t get_attack();
        void set_cell(Cell2D* cell);
        void set_team(int team_id);
    };
}
#endif