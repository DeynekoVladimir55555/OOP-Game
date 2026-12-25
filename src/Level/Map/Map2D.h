#ifndef MAP2D_H
#define MAP2D_H
#include <nlohmann/json_fwd.hpp>
#include "Cell2D.h"

namespace Game{
    class Map2D{
        MapSize2D size;
        Cell2D** map;

    public:
        Map2D();
        ~Map2D();
        void init(MapType2D type, MapSize2D size, bool force_create = false);
        Cell2D* get_cell(int line, int col) const;
        MapSize2D get_size() const;
        void reset_visibility();

        nlohmann::json serialize() const;
        void deserialize(const nlohmann::json& j);
    };
}
#endif