#include <iostream>
#include "HelpAbility.h"
#include "Radar2D.h"
#include "Robot.h"
#include "Cell2D.h"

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

    bool HelpAbility::search(Robot* actor, Radar2D* radar){
        std::vector<Cell2D*> targets = radar->targets({ actor->get_cell() }, OCCUPATED);
        for (Cell2D* pos : targets){
            Robot* unit = pos->get_unit();
            if (unit->same_team(actor)){
                if (unit->hp_procent() <= 0.8){
                    std::cout << "Healig teammate\n";
                    return unit->heal(actor->get_attack());
                }
            }
        }
        return false;
    }
}