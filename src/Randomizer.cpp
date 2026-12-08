#include "Randomizer.h"
#include "Loggers/LoggerSystem.h"

namespace Game{
    Randomizer::Randomizer(){
        this->gen.seed(std::random_device{}());
    }

    Randomizer::~Randomizer(){

    }

    int Randomizer::get_index(int start, int end){        
        if (start > end){
            throw std::logic_error("start is greater end");
        }
        Utils::log.info_log("Generating random integer");
        auto distrib = std::uniform_int_distribution<int>(start, end);
        return distrib(gen);
    }
    
    float Randomizer::get_float(float start, float end){
        if (start > end){
            throw std::logic_error("start is greater end");
        }
        Utils::log.info_log("Generating random float");
        auto distrib = std::uniform_real_distribution<float>(start, end);
        return distrib(gen);
    }
}   