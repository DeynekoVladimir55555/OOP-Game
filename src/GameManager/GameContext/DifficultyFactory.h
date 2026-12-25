#ifndef DIFFICULTY_FACTORY_H
#define DIFFICULTY_FACTORY_H
#include <string>
#include "IGameDifficulty.h"

namespace Game{
    class DifficultyFactory{
        template <typename T>
        static IGameDifficulty* create_instance(){
            return new T();
        }
    public:
        static IGameDifficulty* create(const std::string& name);
    };
}

#endif