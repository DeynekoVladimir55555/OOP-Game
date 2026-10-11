#ifndef CELL2D_H
#define CELL2D_H
#include "../../../Constants.h"

namespace Game{
    class Robot;

    class Cell2D{
        Position2D pos;
        Robot* unit;
        CellStatus status;
        Cell2D* up_cell;
        Cell2D* right_cell;
        Cell2D* down_cell;
        Cell2D* left_cell;
        size_t passability;
        VisibleStatus visibility;

    public:
        Cell2D();
        void init(int x, int y);
        ~Cell2D();

        void set_siblings(Cell2D* up, Cell2D* right, Cell2D* down, Cell2D* left);
        Cell2D* get_sibling(ActionDirection direction);
        ActionDirection get_direction(Cell2D* cell);
        void set_status(CellStatus new_stat);
        CellStatus get_status();
        void set_unit(Robot* unit);
        Robot* get_unit();
        size_t get_passability();
        void set_visibility(VisibleStatus status);
        VisibleStatus get_visibility();
        Position2D get_position();
    };
}
#endif