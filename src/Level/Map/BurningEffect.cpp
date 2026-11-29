#include <iostream>
#include <nlohmann/json.hpp>
#include "BurningEffect.h"
#include "../../Units/Robot.h"
#include "Cell2D.h"

namespace Game{
    const std::string BurningEffect::NAME = BURNING_EFFECT_NAME;

    std::string BurningEffect::get_name() const{
        return NAME;
    }

    bool BurningEffect::apply(Robot* unit){
        Position2D pos = unit->get_cell()->get_position();
        std::cout << "Burning pos " << pos.x + 1 << "," << pos.y + 1 << "\n";
        this->unit = unit;

        IEffect* burning = unit->find_effect("burn");
        if (burning){
            burning->stack(duration);
            return true;
        }

        unit->add_effect(this);
        return true;
    }

    int BurningEffect::stack(int stack_value){
        duration += stack_value;
        return 0;
    }

    void BurningEffect::update(){
        if (!unit || duration == 0){
            return;
        }

        duration--;
        unit->hitted(damage);
    }

    bool BurningEffect::is_active() const{
        return duration != 0;
    }

    nlohmann::json BurningEffect::serialize() const{
        nlohmann::json j;
        j["name"] = NAME;
        j["duration"] = duration;
        j["damage"] = damage;

        return j;
    }

    void BurningEffect::deserialize(const nlohmann::json& j){
        if (j.at("name").get<std::string>() != NAME){
            return;
        }

        duration = j.value("duration", 0);
        damage = j.value("damage", 1);
    }
}