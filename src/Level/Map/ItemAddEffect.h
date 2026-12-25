#ifndef ITEM_ADD_EFFECT_H
#define ITEM_ADD_EFFECT_H
#include <string>
#include "../../Units/Inventory/InventoryItem.h"
#include "IEffect.h"

namespace Game{
    inline static const std::string BASE_ITEM = "heal";
    inline static const std::string ADD_ITEM_EFFECT_NAME = "additem";
    inline static const int ITEM_VALUE = 10;

    class ItemAddEffect : public IEffect{
        static const std::string NAME;
        std::string item;

        InventoryItem* create_item() const;
    public:
        ItemAddEffect():item(BASE_ITEM){}
        ItemAddEffect(std::string item):item(item){}
        std::string get_name() const override;
        bool apply(Robot* unit) override;
        int stack(int stack_value) override;
        void update() override;
        bool is_active() const override;
        nlohmann::json serialize() const override;
        void deserialize(const nlohmann::json& j) override;
    };
}

#endif