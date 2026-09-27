#include "Cell2D.h"

namespace Game{
    enum MapType2D{
        DECART,
        CYCLED
    };

    class Map2D{
        int size_x, size_y;
        Cell2D** map;

    public:
        Map2D(int size_x, int size_y);
        ~Map2D();
        void init(MapType2D type);
    };
}