#ifndef FOG_MANAGER_H
#define FOG_MANAGER_H
#include <vector>
#include "../../Constants.h"
#include "Team/Player.h"

namespace Game{
    class Cell2D;
    class Map2D;

    struct FogCell{
        //bool visible;
        Cell2D* cell;
    };

    class FogManager{
        MapSize2D size;
        FogCell** cells;
        
    public:
        FogManager();
        ~FogManager();
        void init(Map2D* map);
        void refresh(const std::vector<Player*>& players);
        void fog(Position2D pos, int distance);
    };
}

#endif