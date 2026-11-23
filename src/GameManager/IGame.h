#ifndef I_GAME_H
#define I_GAME_H

namespace Game{
    enum GameStatus{
        PLAYING,
        VICTORY,
        DEFEAT,
        EXITED
    };

    class IGame{
    public:
        virtual ~IGame() = default;

        virtual void start_new() = 0;
        virtual GameStatus run() = 0;
    };
}

#endif