#include <iostream>
#include "AttackAbility.h"
#include "Robot.h"
#include "Radar2D.h"
#include "../Level/Map/Cell2D.h"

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
            std::cout << "Cell not found\n";
            return false;
        }
        Robot* target = pos->get_unit();
        if (!target){
            std::cout << "Unit not found\n";
            return false;
        }

        if (target->same_team(attack_args->actor)){
            std::cout << "Attacking friend unit";
            return false;
        }
        target->hitted(attack_args->actor->get_attack());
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