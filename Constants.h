#ifndef CONSTANTS_H
#define CONSTANTS_H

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
        OCCUPATED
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
}
#endif