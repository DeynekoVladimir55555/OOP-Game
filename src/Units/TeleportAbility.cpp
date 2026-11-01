#include <iostream>
#include "TeleportAbility.h"
#include "../Level/Map/Cell2D.h"
#include "Robot.h"
#include "../../Constants.h"

namespace Game{
    bool TeleportAbility::apply(Robot* actor, AbilityArg arg){
        Cell2D** target_pos = std::get_if<Cell2D*>(&arg);
        if (target_pos && (*target_pos)->get_status() == FREE){
            Position2D pos = (*target_pos)->get_position();

            actor->get_cell()->set_status(FREE);
            (*target_pos)->set_status(OCCUPATED);
            (*target_pos)->set_unit(actor);
            actor->set_cell(*target_pos);

            std::cout << "Teleported, " << pos.x << ";" << pos.y << "\n";
            return true;
        }

        return false;
    }
}