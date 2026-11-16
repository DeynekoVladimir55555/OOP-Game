#include <iostream>
#include "OverloadEffect.h"
#include "Robot.h"
#include "Cell2D.h"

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

        Position2D pos = unit->get_cell()->get_position();
        std::cout << "Overload pos " << pos.x + 1 << "," << pos.y + 1 << "\n";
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
}