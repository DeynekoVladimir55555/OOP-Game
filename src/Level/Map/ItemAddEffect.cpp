#include "ItemAddEffect.h"
#include "../../Units/Abilities/IAbility.h"
#include "Robot.h"

namespace Game{
    const std::string ItemAddEffect::NAME = "additem";

    std::string ItemAddEffect::get_name() const{
        return NAME;
    }

    bool ItemAddEffect::apply(Robot* unit){
        IAbility* inventory = unit->find_ability("inventory");
        if (inventory){
            return inventory->apply(InventoryArgs(unit, ADD, create_item()));
        }
        return false;
    }

    InventoryItem* ItemAddEffect::create_item() const{
        return new InventoryItem(item, 10);
    }

    int ItemAddEffect::stack(int stack_value){
        return 0;
    }

    void ItemAddEffect::update(){

    }

    bool ItemAddEffect::is_active() const{
        return false;
    }
}