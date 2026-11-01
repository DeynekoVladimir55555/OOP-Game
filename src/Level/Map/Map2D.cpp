#include "Map2D.h"

namespace Game{
    Map2D::Map2D(){

    }

    Map2D::~Map2D(){
        for (int i = 0; i < this->size.lines; i++){
            delete[] map[i];
        }
        delete[] map;
    }

    void Map2D::init(MapType2D type, MapSize2D size, bool force_create){
        if (!force_create){
            if (size.lines < MIN_MAP_SIZE || size.lines > MAX_MAP_SIZE || size.cols < MIN_MAP_SIZE || size.cols > MAX_MAP_SIZE){
                return;
            }
        }
        this->size = size;
        map = new Cell2D*[size.lines];
        for (int i = 0; i < size.lines; i++){
            map[i] = new Cell2D[size.cols];
        }

        for (int i = 0; i < this->size.lines; i++){
            for (int j = 0; j < this->size.cols; j++){
                this->map[i][j].init(j, i);
            }
        }

        for (int i = 0; i < size.lines; i++){
            for (int j = 0; j < size.cols; j++){
                
                Cell2D* up = nullptr;
                Cell2D* right = nullptr;
                Cell2D* down = nullptr;
                Cell2D* left = nullptr;
                switch (type) {
                    case DECART:{
                        if (i != 0){ up = &map[i-1][j]; }
                        if (i != size.lines - 1){ down = &map[i+1][j]; }
                        if (j != 0){ left = &map[i][j-1]; }
                        if (j != size.cols - 1){ right = &map[i][j+1]; }
                        break;
                    }
                    case CYCLED:{
                        up = &map[(i - 1 + size.lines) % size.lines][j];
                        down = &map[(i + 1) % size.lines][j];
                        left = &map[i][(j - 1 + size.cols) % size.cols];
                        right = &map[i][(j + 1) % size.cols];
                        break;
                    }
                }
                map[i][j].set_siblings(up, right, down, left);
            }
        }
    }

    Cell2D* Map2D::get_cell(int line, int col) const{
        return &map[line][col];
    }

    MapSize2D Map2D::get_size() const{
        return this->size;
    }

    void Map2D::reset_visibility(){
        for (int i = 0; i < this->size.lines; i++){
            for (int j = 0; j < this->size.cols; j++){
                if (map[i][j].get_status() != BLOCKED){
                    map[i][j].set_visibility(INVISIBLE);
                }
            }
        }
    }
}