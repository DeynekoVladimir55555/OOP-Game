#include <functional>
#include <unordered_map>
#include "EffectFactory.h"
#include "IEffect.h"
#include "SlownessEffect.h"
#include "ItemAddEffect.h"
#include "ShieldEffect.h"
#include "BurningEffect.h"
#include "OverloadEffect.h"
#include "../../Loggers/LoggerSystem.h"

namespace Game{
    IEffect* EffectFactory::create(const std::string& name){
        static const std::unordered_map<std::string, std::function<IEffect*()>> effects = {
            {SLOWNESS_EFFECT_NAME, &create_instance<SlownessEffect>},
            {ADD_ITEM_EFFECT_NAME, &create_instance<ItemAddEffect>},
            {SHIELD_EFFECT_NAME, &create_instance<ShieldEffect>},
            {BURNING_EFFECT_NAME, &create_instance<BurningEffect>},
            {OVERLOAD_EFFECT_NAME, &create_instance<OverloadEffect>}
        };

        auto it = effects.find(name);
        if (it != effects.end()){
            Utils::log.info_log("Creating <Effect> object: " + name);
            return it->second();
        }
        return nullptr;
    }
}