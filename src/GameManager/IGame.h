#ifndef I_GAME_H
#define I_GAME_H
#include <nlohmann/json_fwd.hpp>
#include "../../Constants.h"

namespace Game{
    class Level;

    class IGame{
    public:
        virtual ~IGame() = default;
        virtual void init(int level_count) = 0;

        virtual bool start_new() = 0;
        virtual Level* get_level() const = 0;
        virtual GameStatus run() = 0;

        virtual nlohmann::json serialize() const = 0;
        virtual void deserialize(const nlohmann::json& j) = 0;
    };
}

#endif