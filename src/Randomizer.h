#ifndef RANDOMIZER_H
#define RANDOMIZER_H
#include <random>
#include "../Constants.h"

namespace Game{
    class Randomizer{
        std::mt19937 gen;

    public:
        Randomizer();
        ~Randomizer();
        
        size_t get_index(int start, int end);
        float get_float(float start, float end);
    };
}

#endif