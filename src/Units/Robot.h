#ifndef ROBOT_H
#define ROBOT_H
#include <vector>
#include <string>
#include <nlohmann/json_fwd.hpp>
#include "../../Constants.h"
#include "Abilities/AbilityArgs.h"

namespace Game{
    class Cell2D;
    class IAbility;
    class IEffect;
    class Map2D;
    /*
    const struct DEFAULT_ROBOT{
        int team_id = -1;
        size_t max_hp = 1;
        size_t max_energy = 0;
        size_t attack = 0;
        Cell2D* cell = nullptr;
        PlayerType type = BASE;
        size_t speed = 0;
        std::vector<IAbility*> abilities;
    };*/

    class Robot{
        size_t hp, max_hp;
        size_t energy, max_energy;
        size_t attack;
        size_t exp, level_up_exp, level;
        size_t speed;
        int team_id;
        Cell2D* cell;
        PlayerType type;
        std::vector<IAbility*> abilities;
        std::vector<IEffect*> effects;
        int damage_buff;
        int duration;
        bool ability_used = false;

        void level_up();

    public:
        Robot();
        Robot(Robot* robot);

        void init(int team_id, size_t max_hp, size_t max_energy, size_t attack, Cell2D* cell, PlayerType type, size_t speed, std::vector<IAbility*> abilities);
        int team() const;
        bool same_team(Robot* other) const;
        double hp_procent() const;
        void set_hp(size_t hp);
        void set_max_hp(size_t max_hp);
        void set_energy(size_t energy);
        void set_max_energy(size_t max_energy);
        bool increase_exp(size_t exp);
        void hitted(size_t value);
        Cell2D* get_cell() const;
        bool move(ActionDirection direction, size_t speed = 0);
        bool act(Cell2D* cell) const;
        PlayerType get_type() const;
        bool heal(size_t value, bool force_heal = false);
        size_t get_attack() const;
        void set_cell(Cell2D* cell);
        void set_team(int team_id);
        bool is_dead() const;
        const std::vector<IAbility*>& get_abilities() const;
        void add_ability(IAbility* abil);
        size_t get_speed() const;

        IAbility* find_ability(const std::string name) const;
        void regen_energy(size_t value);
        bool spend_energy(size_t value);

        IEffect* find_effect(std::string name);
        void add_effect(IEffect* effect);
        void update_effects();
        void set_buff(int value, int duration);

        void set_ability_used(bool status);
        bool get_ability_used() const;
        void clear_effects();
        void reset_energy();

        nlohmann::json serialize() const;
        void deserialize(const nlohmann::json& j, Map2D* map);
    };
}
#endif