#include <iostream>
#include "MoveAbility.h"
#include "Robot.h"
#include "../Level/Map/Cell2D.h"
#include "../../Constants.h"

namespace Game{
    bool MoveAbility::apply(const AbilityArgs& args, bool energy_cost){
        auto move_args = dynamic_cast<const MoveArgs*>(&args);
        if (!move_args){
            return false;
        }

        if (move_args->direction == NONE){
            return false; //search
        }

        size_t speed = move_args->actor->get_speed();
        Cell2D* pos = move_args->actor->get_cell();
        return move(pos, move_args->direction, speed);
    }

    bool MoveAbility::move(Cell2D* pos, ActionDirection direction, int curr_speed){
        Cell2D* destination = pos->get_sibling(direction);
        if (!destination){
            std::cout << "End of map\n";
            return false;
        }
        if (destination->get_passability() > curr_speed){
            std::cout << "Could not go. Too high passability requared\n";
            return false;
        }

        switch (destination->get_status()){
            case FREE:
                std::cout << "Moving\n"; 
                pos->get_unit()->set_cell(destination);
                pos->set_status(FREE);
                destination->set_unit(pos->get_unit());
                pos->set_unit(nullptr);
                destination->set_status(OCCUPATED);
                move(destination, direction, curr_speed - destination->get_passability());
                return true;
            break;
            case BLOCKED:
                std::cout << "Blocked\n";
            break;
            case OCCUPATED:
                std::cout << "Robot detected\n";
            break;
            case BUILDING:
                std::cout << "Building detected\n";
            break;
        }
        return false;
    }
}