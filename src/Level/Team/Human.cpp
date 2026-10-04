#include "Human.h"
#include "iostream"
#include <string>

namespace Game{
    Human::Human(){
        
    }

    Human::~Human(){
        delete unit;
    }

    void Human::init(int team_id, int visible_distance, Utils::Logger* lg, Cell2D* cell){
        cell->set_visibility(VISIBLE);
        Player::init(team_id, visible_distance, lg, cell);
        this->visible_distance = visible_distance;
        is_dead = false;
        
        unit = new Robot();
        unit->init(team_id, 10, 10, 2, cell, HUMAN, 5);
        cell->set_status(OCCUPATED);

        fog();
    }

    bool Human::make_turn(){
        if (is_dead){
            return false;
        }

        std::string command;
        std::cout << "Enter command\n";
        std::getline(std::cin, command);

        bool action = false;

        if (command == "move up"){
            action |= unit->move(UP);
        } else if (command == "move down"){
            action |= unit->move(DOWN);
        } else if (command == "move right"){
            action |= unit->move(RIGHT);
        } else if (command == "move left"){
            action |= unit->move(LEFT);
        } else if (command == "act up"){
            action |= unit->act(unit->get_cell()->get_sibling(UP));
        } else if (command == "act down"){
            action |= unit->act(unit->get_cell()->get_sibling(DOWN));
        } else if (command == "act left"){
            action |= unit->act(unit->get_cell()->get_sibling(LEFT));
        } else if (command == "act right"){
            action |= unit->act(unit->get_cell()->get_sibling(RIGHT));
        } else {
            std::cout << "Unknown command '" << command << "'. Type 'help' to see commands\n";
            action = make_turn();
        }

        if (!action){
            std::cout << " Unable to run command. Try other\n";
            action = make_turn();
        }

        fog();
        return action;
    }

    PlayerType Human::get_player_type(){
        return HUMAN;
    }

    void Human::fog(){
        Cell2D* start = this->unit->get_cell();
        int count_x = this->visible_distance * 2 + 1, count_y = this->visible_distance * 2 + 1;
        for (int i = 0; i < visible_distance; i++){
            if (!start->get_sibling(DOWN)){
                count_y--;
            } else {
                start = start->get_sibling(DOWN);
            }
            if (!start->get_sibling(RIGHT)){
                count_x--;
            } else {
                start = start->get_sibling(RIGHT);
            }
        }
        start = this->unit->get_cell();
        for (int i = 0; i < visible_distance; i++){
            if (!start->get_sibling(UP)){
                count_y--;
            } else {
                start = start->get_sibling(UP);
            }
            if (!start->get_sibling(LEFT)){
                count_x--;
            } else {
                start = start->get_sibling(LEFT);
            }
        }
        for (int i = 0; i < count_y; i++){
            Cell2D* curr = start;
            for (int j = 0; j < count_x; j++){
                if (curr->get_status() == BLOCKED){
                    curr->set_visibility(PARTICULLARY);
                }
                else{
                    curr->set_visibility(VISIBLE);
                }
                curr = curr->get_sibling(RIGHT);
            }
            start = start->get_sibling(DOWN);
        }
    }
}

/*
int count_x = radius * 2 + 1, count_y = radius * 2 + 1;
        Cell2D* start = unit_pos;
        for (int i = 0; i < radius; i++){
            if (!start->get_sibling(UP)){
                count_y--;
            } else {
                start = start->get_sibling(UP);
            }
            if (!start->get_sibling(LEFT)){
                count_x--;
            } else {
                start = start->get_sibling(LEFT);
            }
        }
        
        for (int i = 0; i < count_y; i++){
            Cell2D* curr = start;
            for (int j = 0; j < count_x; j++){
                if (curr->get_status() == OCCUPATED && curr != unit_pos){
                    bool same_team = curr->get_unit()->same_team(unit_pos->get_unit());
                    if ((friendly && same_team) || (!friendly && !same_team)){
                        return curr->get_unit();
                    }
                }
                curr = curr->get_sibling(RIGHT);
            }
            start = start->get_sibling(DOWN);
        }
        return nullptr;
    }
*/