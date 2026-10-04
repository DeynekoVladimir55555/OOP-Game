#ifndef CONSTANTS_H
#define CONSTANTS_H
#include <cstddef>

namespace Game{
    enum ActionDirection{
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
}
#endif