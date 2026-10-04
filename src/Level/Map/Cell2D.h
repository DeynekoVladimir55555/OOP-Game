#ifndef CELL2D_H
#define CELL2D_H
#include "../../../Constants.h"

namespace Game{
    class Robot;

    class Cell2D{
        int x, y;
        Robot* unit;
        CellStatus status;
        Cell2D* up_cell;
        Cell2D* right_cell;
        Cell2D* down_cell;
        Cell2D* left_cell;
        size_t passability;
        VisibleStatus visibility;

    public:
        Cell2D():Cell2D(0, 0){}
        explicit Cell2D(int x, int y):x(x),y(y),up_cell(nullptr),
        right_cell(nullptr),down_cell(nullptr),left_cell(nullptr),
        status(FREE),passability(2),visibility(INVISIBLE){}
        ~Cell2D(){};

        void set_siblings(Cell2D* up, Cell2D* right, Cell2D* down, Cell2D* left);
        Cell2D* get_sibling(ActionDirection direction);
        void set_status(CellStatus new_stat);
        CellStatus get_status();
        void set_unit(Robot* unit);
        Robot* get_unit();
        size_t get_passability();
        void set_visibility(VisibleStatus status);
        VisibleStatus get_visibility();
    };
}
#endif