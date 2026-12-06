#include <iostream>
#include "TeleportAbility.h"
#include "../../Level/Map/Cell2D.h"
#include "../Robot.h"
#include "../../Level/Map/Radar2D.h"
#include "../../../Constants.h"

namespace Game{
    bool TeleportAbility::apply(const AbilityArgs& args, bool energy_cost){
        auto teleport_args = dynamic_cast<const TeleportArgs*>(&args);
        if (!teleport_args){
            return false;
        }

        if (!check_apply(teleport_args->actor)){
            return false;
        }

        if (energy_cost){
            if (!(teleport_args->actor->spend_energy(40 - level * 2))){
                return false;
            }
        }
        
        TeleportArgs tp_args;
        if (!teleport_args->destination){
            tp_args = search(teleport_args->actor, teleport_args->radar);
        }
        else{
            tp_args = *teleport_args;
        }

        Cell2D* pos = tp_args.actor->get_cell();
        Cell2D* destination = tp_args.destination;
        if (destination->get_status() != FREE){
            return false;
        }

        tp_args.actor->set_cell(destination);
        destination->set_status(OCCUPATED);
        pos->set_status(FREE);
        destination->set_unit(tp_args.actor);
        std::cout << "Teleported\n";

        teleport_args->actor->set_ability_used(true);
        return true;
    }

    TeleportArgs TeleportAbility::search(Robot* actor, Radar2D* radar){
        Cell2D* pos = actor->get_cell();
        std::vector<Cell2D*> targets = radar->far_targets(pos, 1, 5, FREE);
        if (targets.size()){
            int index = rand->get_index(0, targets.size() - 1);
            Cell2D* destination = targets.at(index);
            return TeleportArgs(actor, destination);
        }
        return TeleportArgs(actor, pos);
    }
}