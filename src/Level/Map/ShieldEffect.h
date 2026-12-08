#ifndef SHIELD_EFFECT_H
#define SHIELD_EFFECT_H
#include "IEffect.h"

namespace Game{
    inline static const int BASE_DURABILITY = 100;
    inline static const std::string SHIELD_EFFECT_NAME = "shield";

    class ShieldEffect : public IEffect{
        static const std::string NAME;
        int durability;
    public:
        ShieldEffect():durability(BASE_DURABILITY){}
        ShieldEffect(int durability):durability(durability){}
        std::string get_name() const override;
        bool apply(Robot* unit) override;
        int stack(int stack_value) override;
        void update() override;
        bool is_active() const override;
        nlohmann::json serialize() const override;
        void deserialize(const nlohmann::json& j) override;
    };
}

#endif