#ifndef RANDOM_LEVEL_PROVIDER_H
#define RANDOM_LEVEL_PROVIDER_H
#include "ILevelProvider.h"

namespace Game{
    class RandomLevelProvider : public ILevelProvider{
        float levels_count;
    public:
        RandomLevelProvider(float levels_count);
    };
}

#endif