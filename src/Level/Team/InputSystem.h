#ifndef INPUT_SYSTEM_H
#define INPUT_SYSTEM_H
#include <string>
#include "Constants.h"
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
        SKIP
    };

    class InputSystem{
        std::string command;
        char end;
        std::string inv_arg;
        Position2D com_pos;
        ActionDirection direction;

        ActionDirection read_direction() const;
        Position2D read_position() const;
        std::string read_inv_type() const;
        bool validate_distance(Position2D pos);
        void print_ability(IAbility* ability) const;
    public:
        InputSystem() = default;
        ~InputSystem() = default;
        CommandId read_command(Position2D pos, const std::vector<CommandId>& abils);
        ActionDirection get_direction() const;
        Position2D get_pos() const;
        void help();
        CommandId choose_ability(const std::vector<IAbility*> abils) const;
        CommandId read_ability() const;
        std::string get_inv() const;
    };
}

#endif