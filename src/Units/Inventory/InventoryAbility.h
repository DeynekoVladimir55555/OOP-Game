#ifndef INVENTORY_ABILITY_H
#define INVENTORY_ABILIRY_H
#include <vector>
#include "../Abilities/BaseAbility.h"
#include "InventoryItem.h"

namespace Game{
    class InventoryAbility : public BaseAbility{
        std::vector<InventoryItem*> items;

        void print();
        InventoryItem* find(const std::string name);
    public:
        InventoryAbility() : BaseAbility("inventory", 0, 0, 0){}
        bool apply(const AbilityArgs& args, bool energy_cost = false) override;

        nlohmann::json serialize() const override;
        void deserialize(const nlohmann::json& j) override;
    };
}

#endif