#ifndef I_LEVEL_PROVIDER_H
#define I_LEVEL_PROVIDER_H

namespace Game{
    class Level;
    class Team;

    class ILevelProvider{
    public:
        virtual ~ILevelProvider() = default;

        virtual Level* next_level(Team* player) = 0;
        virtual bool has_next_level() = 0;
    };
}

#endif