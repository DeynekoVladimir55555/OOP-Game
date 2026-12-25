#include <nlohmann/json.hpp>
#include "OverloadEffect.h"
#include "../../GameManager/IOSystem/OutputSystem.h"
#include "../../Units/Robot.h"
#include "Cell2D.h"
#include "../../Loggers/LoggerSystem.h"

namespace Game{
    const std::string OverloadEffect::NAME = OVERLOAD_EFFECT_NAME;

    std::string OverloadEffect::get_name() const{
        return NAME;
    }

    bool OverloadEffect::apply(Robot* unit){
        IEffect* overload = unit->find_effect(OVERLOAD_EFFECT_NAME);
        if (!overload){
            unit->add_effect(new OverloadEffect);
        }

        Position2D pos = unit->get_cell()->get_position();
        out.print_msg({"Overload pos ", std::to_string(pos.x + 1), ",", std::to_string(pos.y + 1), ""});
        Utils::log.game_info_log("Effect applied: " + OVERLOAD_EFFECT_NAME);
        return true;
    }

    int OverloadEffect::stack(int stack_value){
        if (stack_value == 0){
            active = false;
            return 0;
        }
        active = true;
        return 1;
    }

    void OverloadEffect::update(){

    }

    bool OverloadEffect::is_active() const{
        return active;
    }

    nlohmann::json OverloadEffect::serialize() const{
        nlohmann::json j;
        j["name"] = NAME;
        j["active"] = active;
        return j;
    }

    void OverloadEffect::deserialize(const nlohmann::json& j){
        if (j.value("name", "") != NAME){
            return;
        }
        active = j.at("active");
    }
}