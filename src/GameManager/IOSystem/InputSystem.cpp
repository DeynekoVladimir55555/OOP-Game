#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>
#include <algorithm>
#include "InputSystem.h"
#include "OutputSystem.h"
#include "../../../Constants.h"
#include "../../Loggers/LoggerSystem.h"

namespace Game{
    

    CommandId InputSystem::read_command(Position2D pos){
        CommandId com = NULL_COM;
        out.print_msg("Enter command");

        while (com == NULL_COM){
            std::cin >> command;
            auto parse_command = commands.find(command);
            if (parse_command != commands.end()){
                command = parse_command->second;
            }
            else{
                out.print_msg("Unknown command '" + command + "'. Type 'help' to see commands");
                continue;
            }

            if (command == "help"){
                help();
            }
            else if (command == "menu"){
                return EXIT;
            }
            else if (command == "move"){
                com = MOVE;
            }
            else if (command == "attack"){
                com = ATTACK;
            }
            else if (command == "teleport"){
                com = TELEPORT;
            }
            else if (command == "farhit"){
                com = FAR_ATTACK;
            }
            else if (command == "roundhit"){
                com = ROUND_ATTACK;
            }
            else if (command == "heal"){
                com = HEAL;
            }
            else if (command == "inv"){
                com = INVENTORY;
                inv_arg = read_inv_type();
                if (inv_arg == ""){
                    out.print_msg("Incorrect inventory option");
                    com = NULL_COM;
                }
            }
            else if (command == "skip"){
                com = SKIP;
            }
            else {
                com = NULL_COM;
                out.print_msg("Unknown command '" + command + "'. Type 'help' to see commands");
            }

            if (com == MOVE || com == ATTACK){
                direction = read_direction();
                if (direction == NONE){
                    com = NULL_COM;
                }
            }
            else if (com == FAR_ATTACK || com == TELEPORT){
                com_pos = read_position();
                if (com_pos.x == -1){
                    com = NULL_COM;
                    out.print_msg("Invalid command argument. Type 'help' to see possible arguments");
                }
                else if (!validate_distance(pos)){
                com = NULL_COM;
                out.print_msg("Too far");
                }
            }
            while (std::getchar() != '\n'){}
        }
        return com;
    }

    bool InputSystem::validate_distance(Position2D pos){
        int x_dist = std::abs(pos.x - com_pos.x);
        int y_dist = std::abs(pos.y - com_pos.y);
        if (x_dist <= 5 && y_dist <= 5){
            return true;
        }
        return false;
    }

    void InputSystem::help(){
        out.print_msg({ "Here are supported commands\n\n",
                  //move
                  "move <direction>: move with following direction\n",
                  "\tDirections: up, down, left, right\n\tExecute example: move up\n\n",
                  //attack
                  "attack <direction>: attack with following direction\n",
                  "\tDirections: up, down, left, right\n\tExecute example: attack up\n\n",
                  //teleport
                  "teleport <x_val> <y_val>: teleport to a position\n",
                  "\tCells are counted from up-left corner\n",
                  "\tExample: teleports 3 1 teleports to cell at 3 column and 1 line\n\n",
                  //farhit
                  "farhit <x_val> <y_val>: attack enemy from distance\n",
                  "\tWill attack enemy on position x_val,y_val\n",
                  "\tExample: farhit 2 1 attacks enemy at 2 column and 1 line\n\n",
                  //heal
                  "heal: heal yourself\n",
                  "\tRecovers health points\n\tExecute example: heal\n\n",
                  //roundhit
                  "roundhit: hit all enemies around you\n",
                  "\tDeals damage to all nearby enemies\n",
                  "\tExecute example: roundhit\n\n",
                  //inventory
                  "inv <type>: use item from inventory\n",
                  "\tTypes: heal, energy, dmgbuff. To show inventory run with print\n",
                  "\tExecute examples: inv heal, inv print\n\n",
                  //skip
                  "skip: skip turn\n",
                  "\tExecute example: skip\n" }, "", "");
    }

    ActionDirection InputSystem::get_direction() const{
        return direction;
    }

    Position2D InputSystem::get_pos() const{
        return com_pos;
    }

    ActionDirection InputSystem::read_direction() const{
        std::string arg;
        std::cin >> arg;
        auto parse_arg = commands.find(arg);
        if (parse_arg == commands.end()){
            out.print_msg("Incorrect argument: " + arg);
            return NONE;
        }
        else{
            arg = parse_arg->second;
        }
        
        if (arg == "up"){
            return UP;
        }
        else if (arg == "down"){
            return DOWN;
        }
        else if (arg == "left"){
            return LEFT;
        }
        else if (arg == "right"){
            return RIGHT;
        }
        else{
            return NONE;
        }
    }

    Position2D InputSystem::read_position() const{
        int x, y;
        if (!(std::cin >> x) || !(std::cin >> y)){
            return Position2D{-1, -1};
        }
        //out.print_msg(x << ' ' << y << '\n';
        return Position2D{x - 1, y - 1};
    }

    CommandId InputSystem::choose_ability(const std::vector<IAbility*> abils) const{
        out.print_msg("Choose a ability. Variants:");
        out.print_msg("heal, roundhit, farhit, teleport");
        if (abils.size() == 3){
            out.print_msg("You dont have anyone");
            return read_ability();
        }
        out.print_msg("Your current abilities are:");
        for (IAbility* ability : abils){
            print_ability(ability);
        }
        CommandId abil = read_ability();
        return abil;
    }

    void InputSystem::print_ability(IAbility* ability) const{
        std::string name = ability->get_name();
        if (name == "hit" || name == "help" || name == "move" || name == "inventory"){
            return;
        }
        if (name == "tp"){
            out.print_msg("teleport");
        }
        else if (name == "rh"){
            out.print_msg("roundhit");
        }
        else if (name == "fh"){
            out.print_msg("farhit");
        }
        else{
            out.print_msg(name);
        }
        out.print_msg({ " level ",
                        std::to_string(ability->get_level()),
                        "/",
                        (ability->get_max_level() == -1 ? "inf" : std::to_string(ability->get_max_level())),
                        "\n" }, "", "");
    }

    CommandId InputSystem::read_ability() const{
        CommandId res = NULL_COM;
        while (res == NULL_COM){
            std::string abil;
            std::cin >> abil;

            if (abil == "teleport"){
                res = TELEPORT;
            }
            else if (abil == "farhit"){
                res = FAR_ATTACK;
            }
            else if (abil == "roundhit"){
                res = ROUND_ATTACK;
            }
            else if (abil == "heal"){
                res = HEAL;
            }
            else{
                out.print_msg("Incorrect ability. Chose one:\nheal, roundhit, farhit, teleport");
            }
        }
        return res;
    }

    std::string InputSystem::read_inv_type() const{
        std::string arg = "";
        std::cin >> arg;
        if (arg != "heal" && arg != "energy" && arg != "dmgbuff" && arg != "print"){
            return "";
        }
        return arg;
    }

    std::string InputSystem::get_inv(){
        return inv_arg;
    }

    void InputSystem::read_menu_mode(int* mode){
        std::cin >> *mode;
    }

    std::string InputSystem::read_line(){
        std::string line;
        std::cin >> line;
        return line;
    }

    void InputSystem::set_base_config(){
        commands = BASE_COMMAND_NAMES;
    }

    void InputSystem::set_config(std::string file_name){
        std::ifstream file(file_name);
        if (!file){
            out.print_msg("No file, setted to base");
            return;
        }

        nlohmann::json commands_json;
        try{
            file >> commands_json;
        }
        catch (const nlohmann::json::parse_error& e){
            Utils::log.err_log(e.what());
            out.print_msg("Parsing config error. Setted to default");
            return set_base_config();
        }

        commands.clear();
        for (std::string com : COMMANDS){
            try{
                if (!commands.insert({commands_json.at(com), com}).second){
                    throw std::invalid_argument("Dublicate key for command " + com);
                };
            }
            catch (const nlohmann::json::out_of_range& e){
                Utils::log.err_log(e.what());
                out.print_msg("Config error. Set to default");
                return set_base_config();
            }
            catch (const nlohmann::json::type_error& e){
                Utils::log.err_log(e.what());
                out.print_msg("Key type error. Set to default");
                return set_base_config();
            }
            catch (const std::invalid_argument& e){
                Utils::log.err_log(e.what());
                out.print_msg("Dublicate key error. Set to default");
                return set_base_config();
            }
        }
        out.print_msg("Config is set");
    }

    InputSystem& InputSystem::get_instance(){
        static InputSystem instance;
        return instance;
    }
}