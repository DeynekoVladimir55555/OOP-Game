#include <functional>
#include <unordered_map>
#include "EffectFactory.h"
#include "IEffect.h"
#include "SlownessEffect.h"
#include "ItemAddEffect.h"
#include "ShieldEffect.h"
#include "BurningEffect.h"
#include "OverloadEffect.h"

namespace Game{
    IEffect* EffectFactory::create(const std::string& name){
        static const std::unordered_map<std::string, std::function<IEffect*()>> effects = {
            {"slow", &create_instance<SlownessEffect>},
            {"additem", &create_instance<ItemAddEffect>},
            {"shield", &create_instance<ShieldEffect>},
            {"burn", &create_instance<BurningEffect>},
            {"overload", &create_instance<OverloadEffect>}
        };

        auto it = effects.find(name);
        if (it != effects.end()){
            return it->second();
        }
        return nullptr;
    }
}