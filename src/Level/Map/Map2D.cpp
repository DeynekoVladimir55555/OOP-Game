#include "Map2D.h"

namespace Game{
    Map2D::Map2D(int size_x, int size_y)
    :size_x(size_x),size_y(size_y){
        map = new Cell2D*[size_y];
        for (int i = 0; i < size_x; i++){
            map[i] = new Cell2D[size_x];
        }
    }

    Map2D::~Map2D(){
        for (int i = 0; i < size_y; i++){
            delete[] map[i];
        }
        delete[] map;
    }

    void Map2D::init(MapType2D type){
        for (int i = 0; i < size_y; i++){
            for (int j = 0; j < size_x; j++){
                Cell2D* up = nullptr;
                Cell2D* right = nullptr;
                Cell2D* down = nullptr;
                Cell2D* left = nullptr;
                switch (type) {
                    case DECART:{
                        if (i != 0){ up = &map[i-1][j]; }
                        if (i != size_y - 1){down = &map[i][j-1]; }
                        if (j != 0){ left = &map[i-1][j]; }
                        if (j != size_x - 1){right = &map[i][j+1]; }
                        break;
                    }
                    case CYCLED:{
                        up = &map[(i - 1) % size_y][j];
                        down = &map[(i + 1) % size_y][j];
                        left = &map[i][(j - 1) % size_x];
                        right = &map[i][(j + 1) % size_x];
                        break;
                    }
                }
                map[i][j].set_siblings(up, right, down, left);
            }
        }
    }
}