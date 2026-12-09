#include <nlohmann/json.hpp>
#include "../../GameManager/IOSystem/OutputSystem.h"
#include <algorithm>
#include "InventoryAbility.h"
#include "../../Loggers/LoggerSystem.h"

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
                Utils::log.game_info_log("No energy");
                out.print_msg("Added item to inventory");
                items.push_back(inv_args->item);
                return true;
            }
        break;
        case USE: {
            InventoryItem* item = find(inv_args->name);
            if (item){
                Utils::log.game_info_log("No energy");
                out.print_msg("Used item");
                item->apply(actor);
                items.erase(std::remove(items.begin(), items.end(), item));
                return true;
            }
            Utils::log.game_err_log("No item found");
            out.print_msg("No item found");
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
            out.print_msg("Your inventory:");
            for (InventoryItem* item : items){
                item->print();
            }
            return;
        }
        out.print_msg("Your inventory is empty");
    }

    nlohmann::json InventoryAbility::serialize() const{
        nlohmann::json j = BaseAbility::serialize();

        j["items"] = nlohmann::json::array();
        for (InventoryItem* item : items){
            j["items"].push_back(item->serialize());
        }
        return j;
    }

    void InventoryAbility::deserialize(const nlohmann::json& j){
        BaseAbility::deserialize(j);

        if (j["items"].is_array()){
            for (auto item_json : j["items"]){
                InventoryItem* item = new InventoryItem(item_json.at("name"), item_json.at("value"));
                if (item){
                    items.push_back(item);
                }
            }
        }
    }
}