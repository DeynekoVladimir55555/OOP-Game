#ifndef CONSTANTS_H
#define CONSTANTS_H
#include <cstddef>
#include <vector>

namespace Game{
    enum ActionDirection{
        NONE,
        UP,
        DOWN,
        LEFT,
        RIGHT
    };

    enum Actions{
        MOVE,
        ATTACK
    };

    enum CellStatus{
        FREE,
        BLOCKED,
        OCCUPATED,
        BUILDING
    };
    
    enum MapType2D{
        DECART,
        CYCLED
    };

    enum PlayerType{
        HUMAN,
        AI
    };

    enum UnitType{
        ROBOT,
        FACTORY
    };

    enum VisibleStatus{
        VISIBLE,
        PARTICULLARY,
        INVISIBLE
    };

    inline const std::vector<ActionDirection> DIRECTIONS_2D = {
        UP,
        DOWN,
        LEFT,
        RIGHT
    };
}
#endif