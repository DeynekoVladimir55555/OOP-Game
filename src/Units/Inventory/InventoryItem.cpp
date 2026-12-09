#include <nlohmann/json.hpp>
#include "InventoryItem.h"
#include "../Robot.h"
#include "../../GameManager/IOSystem/OutputSystem.h"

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
        out.print_msg({"\t", name, " item"}, "");
    }

    nlohmann::json InventoryItem::serialize() const{
        nlohmann::json j;
        j["name"] = name;
        j["value"] = value;
        return j;
    }

    void InventoryItem::deserialize(const nlohmann::json& j){
        if (j.at("name") != name){
            return;
        }
        value = j.at("value");
    }
}