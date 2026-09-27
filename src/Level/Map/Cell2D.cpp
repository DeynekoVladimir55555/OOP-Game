#include "Cell2D.h"

namespace Game{
    void Cell2D::set_siblings(Cell2D* up, Cell2D* right, Cell2D* down, Cell2D* left){
        up_cell = up;
        right_cell = right;
        down_cell = down;
        left_cell = left;
    }
}