#ifndef EFFECT_FACTORY_H
#define EFFECT_FACTORY_H
#include <string>

namespace Game{
    class IEffect;

    class EffectFactory{
        template <typename T>
        static IEffect* create_instance(){
            return new T();
        }
    public:
        static IEffect* create(const std::string& name);
    };
}

#endif