#include "AttackAbility.h"
#include "../Robot.h"
#include "../../Level/Map/Radar2D.h"
#include "../../Loggers/LoggerSystem.h"
#include "../../GameManager/IOSystem/OutputSystem.h"

namespace Game{
    bool AttackAbility::apply(const AbilityArgs& args, bool energy_cost){
        auto attack_args = dynamic_cast<const AttackArgs*>(&args);
        if (!attack_args){
            return false;
        }

        if (attack_args->direction == NONE){
            return search(attack_args->actor, attack_args->radar);
        }

        Cell2D* pos = attack_args->actor->get_cell()->get_sibling(attack_args->direction);
        if (!pos){
            Utils::log.game_err_log("Not cell found");
            out.print_msg("Cell not found");
            return false;
        }
        Robot* target = pos->get_unit();
        if (!target){
            Utils::log.game_err_log("No unit found");
            out.print_msg("Unit not found");
            return false;
        }

        if (target->same_team(attack_args->actor)){
            Utils::log.game_err_log("Friend attack");
            out.print_msg("Attacking friend unit");
            return false;
        }
        target->hitted(attack_args->actor->get_attack());
        Utils::log.game_info_log("Attacking");
        return true;
    }

    bool AttackAbility::search(Robot* actor, Radar2D* radar){
        std::vector<Cell2D*> targets = radar->targets({ actor->get_cell() }, OCCUPATED);
        for (Cell2D* pos : targets){
            Robot* unit = pos->get_unit();
            if (!(unit->same_team(actor))){
                unit->hitted(actor->get_attack());
                return true;
            }
        }
        return false;
    }
}