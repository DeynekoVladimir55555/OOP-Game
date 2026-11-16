#ifndef MOVE_ABILITY_H
#define MOVE_ABILITY_H
#include "BaseAbility.h"

namespace Game{
    class Cell2D;

    class MoveAbility : public BaseAbility{
        bool move(Cell2D* pos, ActionDirection direction, int speed);
        bool check_movability(Robot* unit);
    public:
        MoveAbility() : BaseAbility("move", 0, -1, 1){}
        bool apply(const AbilityArgs& args, bool energy_cost = true) override;
    };
}

#endif