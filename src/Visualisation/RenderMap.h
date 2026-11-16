#ifndef RENDER_MAP_H
#define RENDER_MAP_H
#include "../Level/Map/Map2D.h"


namespace Utils{
    class Renderer{
        char cell_corner, cell_horisontal, cell_vertical;
        Game::Map2D* map;

        void render_cell_horisontal_line(Game::Cell2D* cell);
        void render_cell_middle_line(Game::Cell2D* cell);
        void render_unit(Game::UnitType unit_type, Game::PlayerType player_type);

    public:
        Renderer();
        ~Renderer();

        void render_map();
        void set_map(Game::Map2D* map);
    };
}
#endif