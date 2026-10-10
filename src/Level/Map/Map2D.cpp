#include "Map2D.h"

namespace Game{
    Map2D::Map2D(){

    }

    Map2D::~Map2D(){
        for (int i = 0; i < lines; i++){
            delete[] map[i];
        }
        delete[] map;
    }

    void Map2D::init(MapType2D type, int lines, int cols){
        this->lines = lines;
        this->cols = cols;
        map = new Cell2D*[lines];
        for (int i = 0; i < lines; i++){
            map[i] = new Cell2D[cols];
        }

        for (int i = 0; i < lines; i++){
            for (int j = 0; j < cols; j++){
                map[i][j].init();
                
                Cell2D* up = nullptr;
                Cell2D* right = nullptr;
                Cell2D* down = nullptr;
                Cell2D* left = nullptr;
                switch (type) {
                    case DECART:{
                        if (i != 0){ up = &map[i-1][j]; }
                        if (i != lines - 1){ down = &map[i+1][j]; }
                        if (j != 0){ left = &map[i][j-1]; }
                        if (j != cols - 1){ right = &map[i][j+1]; }
                        break;
                    }
                    case CYCLED:{
                        up = &map[(i - 1) % lines][j];
                        down = &map[(i + 1) % lines][j];
                        left = &map[i][(j - 1) % cols];
                        right = &map[i][(j + 1) % cols];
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

    int Map2D::line_count(){
        return lines;
    }

    int Map2D::cols_count(){
        return cols;
    }

    void Map2D::reset_visibility(){
        for (int i = 0; i < lines; i++){
            for (int j = 0; j < cols; j++){
                if (map[i][j].get_status() != BLOCKED){
                    map[i][j].set_visibility(INVISIBLE);
                }
            }
        }
    }
}