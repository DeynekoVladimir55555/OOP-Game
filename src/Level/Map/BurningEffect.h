#ifndef BURNING_EFFECT_H
#define BURNING_EFFECT_H
#include "IEffect.h"

namespace Game{
    inline static const int BURNING_DURATION = 3;
    inline static const int BURNING_DAMAGE = 1;
    inline static const std::string BURNING_EFFECT_NAME = "burn";

    class BurningEffect : public IEffect{
        static const std::string NAME;
        Robot* unit;
        int duration;
        int damage;
    public:
        BurningEffect():unit(nullptr),duration(BURNING_DURATION),damage(BURNING_DAMAGE){}
        BurningEffect(int duration):unit(nullptr),duration(duration),damage(BURNING_DAMAGE){}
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