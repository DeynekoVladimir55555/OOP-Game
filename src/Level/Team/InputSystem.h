#ifndef INPUT_SYSTEM_H
#define INPUT_SYSTEM_H
#include <string>
#include "Constants.h"

namespace Game{
    enum CommandId{
        NULL_COM,
        MOVE,
        ATTACK,
        TELEPORT,
        FAR_ATTACK,
        ROUND_ATTACK,
        HEAL,
        HELP
    };

    class InputSystem{
        std::string command;
        char end;
        Position2D com_pos;
        ActionDirection direction;

        ActionDirection read_direction() const;
        Position2D read_position() const;
        bool validate_ability(CommandId com, Position2D pos, const std::vector<CommandId>& abils);
    public:
        InputSystem() = default;
        ~InputSystem() = default;
        CommandId read_command(Position2D pos, const std::vector<CommandId>& abils);
        ActionDirection get_direction() const;
        Position2D get_tp_pos() const;
        void help();
        CommandId choose_ability(const std::vector<CommandId>& abils, const std::vector<int>& lvls) const;
        CommandId read_ability() const;
    };
}

#endif