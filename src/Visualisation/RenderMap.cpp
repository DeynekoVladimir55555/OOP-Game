#include <iostream>
#include "RenderMap.h"
#include "../Level/Team/Player.h"
#include "../Units/Robot.h"
#include "../../Constants.h"


namespace Utils{
    Renderer::Renderer(){
        /*FILE* file = fopen("RenderAttributes.txt", "r");
        if (!file){
            std::cout << "Unable to read attributes from file\n";
            return;
        }*/

        cell_corner = '+';
        cell_horisontal = '-';
        cell_vertical = '|';
    }

    void Renderer::render_cell_horisontal_line(Game::Cell2D* cell){
        std::cout << " " << cell_horisontal << ' ' << cell_corner;
    }

    Renderer& Renderer::get_instance(){
        static Renderer instance;
        return instance;
    }

    void Renderer::render_cell_middle_line(Game::Cell2D* cell){
        if (cell->get_visibility() == Game::INVISIBLE){
            std::cout << " ? " << cell_vertical;
            return;
        }
        switch (cell->get_status()){
            case Game::FREE:
                std::cout << "   " << cell_vertical;
            break;
            case Game::OCCUPATED:
                render_unit(Game::ROBOT, cell->get_unit()->get_type());
            break;
            case Game::BLOCKED:
                std::cout << " x " << cell_vertical;
            break;
            case Game::BUILDING:
                std::cout << " f " << cell_vertical;
            break;
        }
    }

    void Renderer::render_unit(Game::UnitType unit_type, Game::PlayerType player_type){
        switch (unit_type){
            case Game::ROBOT:
                switch (player_type){
                    case Game::HUMAN:
                        std::cout << " R " << cell_vertical;
                    break;
                    case Game::AI:
                        std::cout << " r " << cell_vertical;
                    break;
                }
            break;
            case Game::FACTORY:

            break;
        }
    }

    void Renderer::render_map(){
        Game::MapSize2D size = map->get_size();
        std::cout << "     ";
        for (int i = 0; i < size.cols; i++){
            std::cout << i + 1 << (i < 8 ? "   " : "  ");
        }

        std::cout << "\n" << "   " << cell_corner;
        for (int i = 0; i < size.cols; i++){
            render_cell_horisontal_line(map->get_cell(0, i));
        }
        std::cout << '\n';

        for (int i = 0; i < size.lines; i++){
            for (int j = 0; j < 2; j++){
                if (j == 0){
                    std::cout << i + 1 << (i < 9 ? "  " : " ") <<  cell_vertical;
                } else {
                    std::cout << "   " << cell_corner;
                }
                
                for (int k = 0; k < size.cols; k++){
                    if (j == 0){
                        render_cell_middle_line(map->get_cell(i, k));
                    } else {
                        render_cell_horisontal_line(map->get_cell(i, k));
                    }
                }
                std::cout << '\n';
            }
        }
    }

    void Renderer::set_map(Game::Map2D* map){
        this->map = map;
    }
}

/*
+ - +
|   |
+ - +
*/