#include <iostream>
#include "InventoryItem.h"
#include "Robot.h"

namespace Game{
    InventoryItem::InventoryItem(std::string name, int value){
        this->name = name;
        this->value = value;
    }

    void InventoryItem::apply(Robot* actor){
        if (name == "heal"){
            actor->heal(value);
        }
        if (name == "energy"){
            actor->regen_energy(value);
        }
        if (name == "dmgbuff"){
            actor->set_buff(value, 3);
        }
    }

    std::string InventoryItem::get_name() const{
        return name;
    }

    void InventoryItem::print(){
        std::cout << "\t" << name << " item" << "\n";
    }
}