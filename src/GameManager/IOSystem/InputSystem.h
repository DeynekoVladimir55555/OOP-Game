#ifndef INPUT_SYSTEM_H
#define INPUT_SYSTEM_H
#include <string>
#include <unordered_map>
#include "../../../Constants.h"
#include "../../Units/Abilities/IAbility.h"

namespace Game{
    enum CommandId{
        NULL_COM,
        MOVE,
        ATTACK,
        TELEPORT,
        FAR_ATTACK,
        ROUND_ATTACK,
        HEAL,
        HELP,
        INVENTORY,
        SKIP,
        EXIT
    };

    class InputSystem{
        std::unordered_map<std::string, std::string> commands;
        std::string command;
        std::string inv_arg;
        Position2D com_pos;
        ActionDirection direction;

        InputSystem() = default;
        ~InputSystem() = default;

        ActionDirection read_direction() const;
        Position2D read_position() const;
        std::string read_inv_type() const;
        bool validate_distance(Position2D pos);
        void print_ability(IAbility* ability) const;
        void set_base_config();
    public:
        InputSystem(const InputSystem&) = delete;
        InputSystem& operator=(const InputSystem&) = delete;
        static InputSystem& get_instance();
        void set_config(std::string file);

        
        CommandId read_command(Position2D pos);
        ActionDirection get_direction() const;
        Position2D get_pos() const;
        void help();
        CommandId choose_ability(const std::vector<IAbility*> abils) const;
        CommandId read_ability() const;
        std::string get_inv();
        static std::string read_line();

        void read_menu_mode(int* mode);
    };

    inline static const std::string CONFIG_NAME = "build/config.json";
    inline static const std::vector<std::string> COMMANDS = {
        "move",
        "attack",
        "up",
        "down",
        "left",
        "right",
        "roundhit",
        "farhit",
        "heal",
        "teleport",
        "menu",
        "help",
        "inv",
        "skip"
    };
    inline static const std::unordered_map<std::string, std::string> BASE_COMMAND_NAMES = {
        {"move", "move"},
        {"attack", "attack"},
        {"up", "up"},
        {"down", "down"},
        {"left", "left"},
        {"right", "right"},
        {"roundhit", "roundhit"},
        {"farhit", "farhit"},
        {"heal", "heal"},
        {"teleport", "teleport"},
        {"menu", "menu"},
        {"help", "help"},
        {"inv", "inv"},
        {"skip", "skip"}
    };

    inline InputSystem& input = InputSystem::get_instance();
}

#endif