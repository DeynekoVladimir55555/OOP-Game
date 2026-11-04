#include "SlownessEffect.h"
#include "Robot.h"

namespace Game{
    const std::string SlownessEffect::NAME = "slow";

    std::string SlownessEffect::get_name() const{
        return NAME;
    }

    bool SlownessEffect::apply(Robot* unit){
        IEffect* effect = unit->find_effect("slow");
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
}