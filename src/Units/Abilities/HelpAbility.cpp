#include "HelpAbility.h"
#include "../../Level/Map/Radar2D.h"
#include "../Robot.h"
#include "../../Level/Map/Cell2D.h"
#include "../../Loggers/LoggerSystem.h"
#include "../../GameManager/IOSystem/OutputSystem.h"

namespace Game{
    bool HelpAbility::apply(const AbilityArgs& args, bool energy_cost){
        auto help_args = dynamic_cast<const HelpArgs*>(&args);
        if (!help_args){
            return false;
        }
        
        if (help_args->direction == NONE){
            return search(help_args->actor, help_args->radar);
        }

        Cell2D* target_cell = help_args->actor->get_cell()->get_sibling(help_args->direction);
        if (!target_cell){
            Utils::log.game_err_log("No cell found");
            out.print_msg("Cell not found");
            return false;
        }

        Robot* target = target_cell->get_unit();
        if (!target){
            Utils::log.game_err_log("No unit found");
            out.print_msg("Unit not found");
            return false;
        }

        if (target->same_team(help_args->actor)){
            Utils::log.game_info_log("Healing other");
            return target->heal(help_args->actor->get_attack());
        }

        Utils::log.game_err_log("Healing enemy");
        out.print_msg("Healing enemy unit");
        return false;
    }

    bool HelpAbility::search(Robot* actor, Radar2D* radar){
        std::vector<Cell2D*> targets = radar->targets({ actor->get_cell() }, OCCUPATED);
        for (Cell2D* pos : targets){
            Robot* unit = pos->get_unit();
            if (unit->same_team(actor)){
                if (unit->hp_procent() <= 0.8){
                    Utils::log.game_info_log("Healing other");
                    out.print_msg("Healig teammate");
                    return unit->heal(actor->get_attack());
                }
            }
        }
        return false;
    }
}