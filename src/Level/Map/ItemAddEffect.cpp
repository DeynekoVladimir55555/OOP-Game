#include <nlohmann/json.hpp>
#include "ItemAddEffect.h"
#include "../../Units/Abilities/IAbility.h"
#include "../../Units/Robot.h"
#include "../../Loggers/LoggerSystem.h"

namespace Game{
    const std::string ItemAddEffect::NAME = ADD_ITEM_EFFECT_NAME;

    std::string ItemAddEffect::get_name() const{
        return NAME;
    }

    bool ItemAddEffect::apply(Robot* unit){
        IAbility* inventory = unit->find_ability("inventory");
        if (inventory){
            Utils::log.game_info_log("Effect applied: " + ADD_ITEM_EFFECT_NAME);
            return inventory->apply(InventoryArgs(unit, ADD, create_item()));
        }
        return false;
    }

    InventoryItem* ItemAddEffect::create_item() const{
        return new InventoryItem(item, ITEM_VALUE);
    }

    int ItemAddEffect::stack(int stack_value){
        return 0;
    }

    void ItemAddEffect::update(){

    }

    bool ItemAddEffect::is_active() const{
        return false;
    }

    nlohmann::json ItemAddEffect::serialize() const{
        nlohmann::json j;
        j["name"] = NAME;
        j["item"] = item;

        return j;
    }

    void ItemAddEffect::deserialize(const nlohmann::json& j){
        if (j.value("name", "") != NAME){
            return;
        }
        item = j.at("item");
    }
}