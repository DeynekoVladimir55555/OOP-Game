#include "OverloadEffect.h"
#include "Robot.h"

namespace Game{
    const std::string OverloadEffect::NAME = "overload";

    std::string OverloadEffect::get_name() const{
        return NAME;
    }

    bool OverloadEffect::apply(Robot* unit){
        IEffect* overload = unit->find_effect("overload");
        if (!overload){
            unit->add_effect(new OverloadEffect);
        }
        return true;
    }

    int OverloadEffect::stack(int stack_value){
        if (stack_value = 0){
            active = false;
        }
        return 0;
    }

    void OverloadEffect::update(){

    }

    bool OverloadEffect::is_active() const{
        return active;
    }
}