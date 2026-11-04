#include <iostream>
#include "TeleportAbility.h"
#include "../Level/Map/Cell2D.h"
#include "Robot.h"
#include "../../Constants.h"

namespace Game{
    bool TeleportAbility::apply(const AbilityArgs& args){
        auto teleport_args = dynamic_cast<const TeleportArgs*>(&args);
        if (!teleport_args){
            return false;
        }
        
        if (!teleport_args->destination){
            return false; //search
        }

        Cell2D* pos = teleport_args->actor->get_cell();
        Cell2D* destination = teleport_args->destination;
        if (destination->get_status() != FREE){
            return false;
        }

        teleport_args->actor->set_cell(destination);
        destination->set_status(OCCUPATED);
        pos->set_status(FREE);
        destination->set_unit(teleport_args->actor);
        return true;
    }
}