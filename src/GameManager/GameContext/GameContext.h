#ifndef GAME_CONTEXT_H
#define GAME_CONTEXT_H
#include <nlohmann/json_fwd.hpp>

namespace Game{
    class IGameDifficulty;

    class GameContext{
        IGameDifficulty* difficulty = nullptr;
        
        GameContext() = default;
        ~GameContext() = default;

        void clear_difficulty();
    public:
        GameContext(const GameContext&) = delete;
        GameContext& operator=(const GameContext&) = delete;
        static GameContext& get_instance();

        void set_difficulty(IGameDifficulty* difficulty);
        IGameDifficulty* get_difficulty() const;
        void load_difficulty(const nlohmann::json& j);
        nlohmann::json save_difficulty();
    };

    inline GameContext& context = GameContext::get_instance();
}

#endif