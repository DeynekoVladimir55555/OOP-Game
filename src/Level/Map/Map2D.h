#ifndef MAP2D_H
#define MAP2D_H
#include "Cell2D.h"

namespace Game{
    class Map2D{
        int lines, cols;
        Cell2D** map;

    public:
        Map2D();
        ~Map2D();
        void init(MapType2D type, int lines, int cols);
        Cell2D* get_cell(int line, int col) const;
        int line_count();
        int cols_count();
        void reset_visibility();
    };
}
#endif