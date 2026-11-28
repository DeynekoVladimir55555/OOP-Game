#ifndef INVENTORY_ITEM_H
#define INVENTORY_ITEM_H
#include <string>
#include <nlohmann/json_fwd.hpp>

namespace Game{
    class Robot;

    class InventoryItem{
        std::string name;
        int value;
    public:
        InventoryItem(std::string name, int value);
        std::string get_name() const;
        void apply(Robot* actor);
        void print();

        nlohmann::json serialize() const;
        void deserialize(const nlohmann::json& j);
    };
}

#endif