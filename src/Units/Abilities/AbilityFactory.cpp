#include <functional>
#include <unordered_map>
#include "AbilityFactory.h"
#include "IAbility.h"
#include "MoveAbility.h"
#include "AttackAbility.h"
#include "FarAttackAbility.h"
#include "HealAbility.h"
#include "HelpAbility.h"
#include "RoundAttackAbility.h"
#include "TeleportAbility.h"
#include "../Inventory/InventoryAbility.h"
#include "../../Loggers/LoggerSystem.h"

namespace Game{
    IAbility* AbilityFactory::create(const std::string& name){
        static const std::unordered_map<std::string, std::function<IAbility*()>> abilities = {
            {"move", &create_instance<MoveAbility>},
            {"hit", &create_instance<AttackAbility>},
            {"farhit", &create_instance<FarAttackAbility>},
            {"heal", &create_instance<HealAbility>},
            {"help", &create_instance<HelpAbility>},
            {"roundhit", &create_instance<RoundAttackAbility>},
            {"teleport", &create_instance<TeleportAbility>},
            {"inventory", &create_instance<InventoryAbility>}
        };
        
        auto it = abilities.find(name);
        if (it != abilities.end()){
            Utils::log.info_log("Creating <Ability> object: " + name);
            return it->second();
        }
        return nullptr;
    }
}