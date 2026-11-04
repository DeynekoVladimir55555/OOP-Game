#include "BurningEffect.h"
#include "Robot.h"

namespace Game{
    const std::string BurningEffect::NAME = "burn";

    std::string BurningEffect::get_name() const{
        return NAME;
    }

    bool BurningEffect::apply(Robot* unit){
        if (!this->unit){
            this->unit = unit;
        }
        else if (this->unit != unit){
            return false;
        }

        IEffect* burning = unit->find_effect("burn");
        if (burning){
            burning->stack(duration);
            return true;
        }

        unit->add_effect(new BurningEffect(duration));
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
}