#ifndef CONSTANTS_H
#define CONSTANTS_H
#include <cstddef>
#include <vector>

namespace Game{
    struct Position2D{
        int x;
        int y;
    };

    struct MapSize2D{
        int lines;
        int cols;
    };

    enum ActionDirection{
        NONE,
        UP,
        DOWN,
        LEFT,
        RIGHT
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
        BASE,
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

    enum GameStatus{
        PLAYING,
        VICTORY,
        DEFEAT,
        EXITED,
        ENDED,
        ERROR
    };

    inline const std::vector<ActionDirection> DIRECTIONS_2D = {
        UP,
        DOWN,
        LEFT,
        RIGHT
    };
    inline const int MIN_MAP_SIZE = 15, MAX_MAP_SIZE = 50;
    inline const size_t ENERGY_REGEN = 10;
}
#endif