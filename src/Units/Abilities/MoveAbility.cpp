#include "MoveAbility.h"
#include "../Robot.h"
#include "../../Level/Map/Radar2D.h"
#include "../../Level/Map/IEffect.h"
#include "../../Level/Map/Cell2D.h"
#include "../../../Constants.h"
#include "../../Loggers/LoggerSystem.h"
#include "../../GameManager/IOSystem/OutputSystem.h"
#include "../../Randomizer.h"

namespace Game{
    bool MoveAbility::apply(const AbilityArgs& args, bool energy_cost){
        auto move_args = dynamic_cast<const MoveArgs*>(&args);
        if (!move_args){
            return false;
        }

        size_t speed = move_args->actor->get_speed();
        Cell2D* pos = move_args->actor->get_cell();
        ActionDirection direction = move_args->direction;
        if (direction == NONE){
            std::vector<Cell2D*> targets = move_args->radar->targets({ pos }, FREE);
            if (targets.size() == 0){
                return false;
            }
            Randomizer r;
            int index = r.get_index(0, targets.size() - 1);
            direction = pos->get_direction(targets.at(index));
        }

        return move(pos, direction, speed);
    }

    bool MoveAbility::move(Cell2D* pos, ActionDirection direction, int curr_speed){
        if (!check_movability(pos->get_unit())){
            Utils::log.game_err_log("Moving is blocked");
            out.print_msg("Slow, could not move");
            return false;
        }
        
        Cell2D* destination = pos->get_sibling(direction);
        if (!destination){
            Utils::log.game_err_log("No cell found");
            out.print_msg("End of map");
            return false;
        }
        if (destination->get_passability() > curr_speed){
            Utils::log.game_err_log("Low passability for moving");
            out.print_msg("Could not go. Too high passability requared");
            return false;
        }

        switch (destination->get_status()){
            case FREE:
                Utils::log.game_info_log("Moving");
                out.print_msg("Moving"); 
                pos->get_unit()->set_cell(destination);
                pos->set_status(FREE);
                destination->set_unit(pos->get_unit());
                pos->set_unit(nullptr);
                destination->set_status(OCCUPATED);
                move(destination, direction, curr_speed - destination->get_passability());
                return true;
            break;
            case BLOCKED:
                Utils::log.game_err_log("Moving into blocked cell");
                out.print_msg("Blocked");
            break;
            case OCCUPATED:
                Utils::log.game_err_log("Moveng into occupated cell");
                out.print_msg("Robot detected");
            break;
            case BUILDING:
                Utils::log.game_err_log("Moving into bulding");
                out.print_msg("Building detected");
            break;
        }
        return false;
    }

    bool MoveAbility::check_movability(Robot* unit){
        IEffect* slowness = unit->find_effect("slow");
        if (!slowness){
            return true;
        }

        if (slowness->is_active()){
            return false;
        }

        return true;
    }
}