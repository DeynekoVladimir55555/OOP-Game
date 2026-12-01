#ifndef ABILITY_ARGS_H
#define ABILITY_ARGS_H
#include "../../../Constants.h"
#include "../Inventory/InventoryItem.h"
#include "../Robot.h"

namespace Game{
    class Robot;
    class Radar2D;
    class Cell2D;

    struct AbilityArgs{
        virtual ~AbilityArgs() = default;
    };

    struct MoveArgs : AbilityArgs{
        Robot* actor;
        ActionDirection direction;
        Radar2D* radar;

        MoveArgs(Robot* actor, ActionDirection direction)
                :actor(actor),direction(direction),radar(nullptr){}
        MoveArgs(Robot* actor, Radar2D* radar)
                :actor(actor),direction(NONE),radar(radar){}
    };

    struct AttackArgs : AbilityArgs{
        Robot* actor;
        ActionDirection direction;
        Radar2D* radar;

        AttackArgs(Robot* actor, ActionDirection direction)
                   :actor(actor),direction(direction),radar(nullptr){}
        AttackArgs(Robot* actor, Radar2D* radar)
                   :actor(actor),direction(NONE),radar(radar){}
    };

    struct HealArgs : AbilityArgs{
        Robot* actor;

        HealArgs(Robot* actor)
                :actor(actor){}
    };

    struct HelpArgs : AbilityArgs{
        Robot* actor;
        ActionDirection direction;
        Radar2D* radar;

        HelpArgs(Robot* actor, ActionDirection direction)
                :actor(actor),direction(direction),radar(nullptr){}
        HelpArgs(Robot* actor, Radar2D* radar)
                :actor(actor),direction(NONE),radar(radar){}
    };

    struct TeleportArgs : AbilityArgs{
        Robot* actor;
        Cell2D* destination;
        Radar2D* radar;

        TeleportArgs(){}
        TeleportArgs(Robot* actor, Cell2D* destination)
                    :actor(actor),destination(destination),radar(nullptr){}
        TeleportArgs(Robot* actor, Radar2D* radar)
                    :actor(actor),destination(nullptr),radar(radar){}
    };

    struct FarAttackArgs : AbilityArgs{
        Robot* actor;
        Cell2D* target;

        FarAttackArgs(Robot* actor, Cell2D* target)
                     :actor(actor),target(target){}
    };

    struct RoundAttackArgs : AbilityArgs{
        Robot* actor;
        Radar2D* radar;

        RoundAttackArgs(Robot* actor, Radar2D* radar)
                        :actor(actor),radar(radar){}
    };

    enum InventoryOperation{
        ADD,
        USE,
        PRINT
    };

    struct InventoryArgs : AbilityArgs{
        Robot* actor;
        InventoryOperation operation;
        InventoryItem* item;
        const std::string name;

        InventoryArgs(Robot* actor, InventoryOperation operation, std::string name)
                      :actor(actor),operation(operation),item(nullptr),name(name){}
        InventoryArgs(Robot* actor, InventoryOperation operation, InventoryItem* item)
                      :actor(actor),operation(operation),item(item),name(""){}
    };
}
#endif