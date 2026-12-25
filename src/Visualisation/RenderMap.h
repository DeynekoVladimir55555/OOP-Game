#ifndef RENDER_MAP_H
#define RENDER_MAP_H
#include "../Level/Map/Map2D.h"


namespace Utils{
    class Renderer{
        char cell_corner, cell_horisontal, cell_vertical;
        Game::Map2D* map;

        Renderer();
        ~Renderer() = default;

        void render_cell_horisontal_line(Game::Cell2D* cell);
        void render_cell_middle_line(Game::Cell2D* cell);
        void render_unit(Game::UnitType unit_type, Game::PlayerType player_type);

    public:
        Renderer(const Renderer&) = delete;
        Renderer operator=(const Renderer&) = delete;
        static Renderer& get_instance();

        void render_map();
        void set_map(Game::Map2D* map);
    };

    inline Renderer& render = Renderer::get_instance();
}
#endif