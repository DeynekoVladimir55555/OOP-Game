#ifndef INVENTORY_ITEM_H
#define INVENTORY_ITEM_H
#include <string>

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
    };
}

#endif