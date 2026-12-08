#include <nlohmann/json.hpp>
#include "SlownessEffect.h"
#include "../../GameManager/IOSystem/OutputSystem.h"
#include "../../Units/Robot.h"
#include "Cell2D.h"
#include "../../Loggers/LoggerSystem.h"

namespace Game{
    const std::string SlownessEffect::NAME = SLOWNESS_EFFECT_NAME;

    std::string SlownessEffect::get_name() const{
        return NAME;
    }

    bool SlownessEffect::apply(Robot* unit){
        Position2D pos = unit->get_cell()->get_position();
        out.print_msg({"Slowness pos ", std::to_string(pos.x + 1), ",", std::to_string(pos.y + 1)}, "");
        Utils::log.game_info_log("Effect applied: " + SLOWNESS_EFFECT_NAME);
        IEffect* effect = unit->find_effect(SLOWNESS_EFFECT_NAME);
        if (effect){
            return effect->stack(duration);
        }

        unit->add_effect(new SlownessEffect);
        return true;
    }

    int SlownessEffect::stack(int stack_value){
        duration += stack_value;
        return 0;
    }

    void SlownessEffect::update(){
        if (duration > 0){
            duration--;
        }
    }

    bool SlownessEffect::is_active() const{
        return duration != 0;
    }

    nlohmann::json SlownessEffect::serialize() const{
        nlohmann::json j;
        j["name"] = NAME;
        j["duration"] = duration;
        return j;
    }

    void SlownessEffect::deserialize(const nlohmann::json& j){
        if (j.at("name") != NAME){
            return;
        }
        duration = j.at("duration");
    }
}