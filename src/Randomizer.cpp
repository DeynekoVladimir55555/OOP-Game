#include "Randomizer.h"

namespace Game{
    Randomizer::Randomizer(){
        this->gen.seed(std::random_device{}());
    }

    Randomizer::~Randomizer(){

    }

    size_t Randomizer::get_index(int start, int end){        
        auto distrib = std::uniform_int_distribution<size_t>(start, end);
        return distrib(gen);
    }
    
    float Randomizer::get_float(float start, float end){
        auto distrib = std::uniform_real_distribution<float>(start, end);
        return distrib(gen);
    }
}   