#include <nlohmann/json.hpp>
#include "../../GameManager/IOSystem/OutputSystem.h"
#include "ShieldEffect.h"
#include "../../Units/Robot.h"
#include "Cell2D.h"
#include "../../Loggers/LoggerSystem.h"

namespace Game{
    const std::string ShieldEffect::NAME = SHIELD_EFFECT_NAME;

    std::string ShieldEffect::get_name() const{
        return NAME;
    }

    bool ShieldEffect::apply(Robot* unit){
        Position2D pos = unit->get_cell()->get_position();
        out.print_msg({"Shield pos ", std::to_string(pos.x + 1), ",", std::to_string(pos.y + 1), "\n"}, "");
        Utils::log.game_info_log("Effect applied: " + SHIELD_EFFECT_NAME);

        IEffect* shield = unit->find_effect(SHIELD_EFFECT_NAME);
        if (shield){
            return stack(BASE_DURABILITY);
        }

        unit->add_effect(new ShieldEffect);
        return true;
    }

    int ShieldEffect::stack(int stack_value){
        if (stack_value >= 0){
            out.print_msg({"Increased shield", std::to_string(stack_value)});
            durability += stack_value;
            return 0;
        }

        int damage = 0;
        durability += stack_value;
        if (durability < 0){
            damage = -durability;
            durability = 0;
        }
        
        out.print_msg({"Blocked damage", std::to_string(-(stack_value) - damage)});
        return damage;
    }

    void ShieldEffect::update(){

    }

    bool ShieldEffect::is_active() const{
        return durability != 0;
    }

    nlohmann::json ShieldEffect::serialize() const{
        nlohmann::json j;
        j["name"] = NAME;
        j["durability"] = durability;
        return j;
    }

    void ShieldEffect::deserialize(const nlohmann::json& j){
        if (j.at("name") != NAME){
            return;
        }
        auto debug = j.dump(2);
        durability = j.at("durability");
    }
}