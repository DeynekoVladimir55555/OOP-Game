#include <iostream>
#include "HelpAbility.h"
#include "Robot.h"
#include "Cell2D.h"

namespace Game{
    bool HelpAbility::apply(const AbilityArgs& args, bool energy_cost){
        auto help_args = dynamic_cast<const HelpArgs*>(&args);
        if (!help_args){
            return false;
        }
        
        if (help_args->direction == NONE){
            return search_apply(*help_args);
        }

        Cell2D* target_cell = help_args->actor->get_cell()->get_sibling(help_args->direction);
        if (!target_cell){
            std::cout << "Cell not found\n";
            return false;
        }

        Robot* target = target_cell->get_unit();
        if (!target){
            std::cout << "Unit not found\n";
            return false;
        }

        if (target->same_team(help_args->actor)){
            return target->heal(help_args->actor->get_attack());
        }

        std::cout << "Healing enemy unit\n";
        return false;
    }

    bool HelpAbility::search_apply(const HelpArgs& args){
        return true; // todo
    }
}