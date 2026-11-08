#include <iostream>
#include "ShieldEffect.h"
#include "Robot.h"
#include "Cell2D.h"

namespace Game{
    const std::string ShieldEffect::NAME = "shield";

    std::string ShieldEffect::get_name() const{
        return NAME;
    }

    bool ShieldEffect::apply(Robot* unit){
        Position2D pos = unit->get_cell()->get_position();
        std::cout << "Shield pos " << pos.x + 1 << "," << pos.y + 1 << "\n";
        IEffect* shield = unit->find_effect("shield");
        if (shield){
            return stack(BASE_DURABILITY);
        }

        unit->add_effect(new ShieldEffect);
        return true;
    }

    int ShieldEffect::stack(int stack_value){
        if (stack_value >= 0){
            std::cout << "Increased shield " << stack_value << "\n";
            durability += stack_value;
            return 0;
        }

        int damage = 0;
        durability += stack_value;
        if (durability < 0){
            damage = -durability;
            durability = 0;
        }
        
        std::cout << "Blocked damage " << -(stack_value) - damage << "\n";
        return damage;
    }

    void ShieldEffect::update(){

    }

    bool ShieldEffect::is_active() const{
        return durability != 0;
    }
}