#include <iostream>
#include <algorithm>
#include "InventoryAbility.h"

namespace Game{
    bool InventoryAbility::apply(const AbilityArgs& args, bool energy_cost){
        auto inv_args = dynamic_cast<const InventoryArgs*>(&args);
        if (!inv_args){
            return false;
        }

        InventoryOperation action = inv_args->operation;
        Robot* actor = inv_args->actor;
        switch (action){
        case ADD:
            if (inv_args->item){
                std::cout << "Added item to inventory\n";
                items.push_back(inv_args->item);
                return true;
            }
        break;
        case USE: {
            InventoryItem* item = find(inv_args->name);
            if (item){
                std::cout << "Used item\n";
                item->apply(actor);
                items.erase(std::remove(items.begin(), items.end(), item));
                return true;
            }
            std::cout << "No item found\n";
        break;
        }
        case PRINT:
            print();
            return true;
        break;
        }

        return false;
    }

    InventoryItem* InventoryAbility::find(const std::string name){
        for (InventoryItem* item : items){
            if (item->get_name() == name){
                return item;
            }
        }
        return nullptr;
    }

    void InventoryAbility::print(){
        if (items.size()){
            std::cout << "Your inventory:\n";
            for (InventoryItem* item : items){
                item->print();
            }
            return;
        }
        std::cout << "Your inventory is empty\n";
    }
}