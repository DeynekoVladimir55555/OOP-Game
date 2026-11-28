#ifndef ABILITY_FACTORY_H
#define ABILITY_FACTORY_H
#include <string>

namespace Game{
    class IAbility;

    class AbilityFactory{
        template <typename T>
        static IAbility* create_instance(){
            return new T();
        }
    public:
        static IAbility* create(const std::string& name);
    };
}

#endif