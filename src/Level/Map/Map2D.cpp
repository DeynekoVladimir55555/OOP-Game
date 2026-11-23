#include <nlohmann/json.hpp>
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

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(MapSize2D, lines, cols)

    nlohmann::json Map2D::serialize() const{
        nlohmann::json j;
        j["MapSize"] = size;
        
        j["cells"] = nlohmann::json::array();
        for (size_t line = 0; line < size.lines; line++){
            for (size_t col = 0; col < size.cols; col++){
                if (Cell2D* cell = get_cell(line, col)){
                    j["cells"].push_back(cell->serialize());
                }
            }
        }
        return j;
    }

    void Map2D::deserialize(const nlohmann::json& j){
        init(DECART, j.at("MapSize"), true);
        if (j.contains("cells") && j["cells"].is_array()){
            for (const auto& cell_json : j["cells"]){
                int x = cell_json.value("x", -1);
                int y = cell_json.value("y", -1);
                if (Cell2D* cell = get_cell(y, x)){
                    cell->deserialize(cell_json);
                }
            }
        }
    }
}