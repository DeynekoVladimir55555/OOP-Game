#include "Human.h"
#include "iostream"
#include <string>

namespace Game{
    Human::Human(){
        
    }

    Human::~Human(){
        delete unit;
    }

    void Human::init(int team_id, Utils::Logger* lg, Cell2D* cell){
        Player::init(team_id, lg, cell);
        is_dead = false;
        
        unit = new Robot();
        unit->init(team_id, 10, 10, 2, cell, HUMAN);
        cell->set_status(OCCUPATED);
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
        
        return action;
    }

    PlayerType Human::get_player_type(){
        return HUMAN;
    }
}