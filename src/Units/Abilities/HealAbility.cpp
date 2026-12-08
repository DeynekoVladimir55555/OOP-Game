#include "HealAbility.h"
#include "../Robot.h"
#include "../../Loggers/LoggerSystem.h"
#include "../../GameManager/IOSystem/OutputSystem.h"

namespace Game{
    bool HealAbility::apply(const AbilityArgs& args, bool energy_cost){
        auto heal_args = dynamic_cast<const HealArgs*>(&args);
        if (!heal_args){
            return false;
        }

        if (!check_apply(heal_args->actor)){
            return false;
        }

        if (energy_cost){
            if (!(heal_args->actor->spend_energy(10))){
                Utils::log.game_err_log("No energy");
                return false;
            }
        }
        
        Utils::log.game_info_log("Healing");
        heal_args->actor->set_ability_used(true);
        int value = level * 10;
        out.print_msg({"Healed self", std::to_string(value)});
        return heal_args->actor->heal(value, true);
    }
}