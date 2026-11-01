#ifndef I_ABILITY
#define I_ABILITY
#include <variant>

namespace Game{
    class Robot;
    class Cell2D;
    using AbilityArg = std::variant<Robot*, Cell2D*>;

    class IAbility{
    public:
        virtual ~IAbility() = default;
        virtual bool apply(Robot* actor, AbilityArg args) = 0;
    };
}

#endif