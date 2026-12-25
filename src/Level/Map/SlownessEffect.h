#ifndef SLOWNESS_EFFECT_H
#define SLOWNESS_EFFECT_H
#include "IEffect.h"

namespace Game{
    inline static const int SLOWNESS_DURATION = 2;
    inline static const std::string SLOWNESS_EFFECT_NAME = "slow";

    class SlownessEffect : public IEffect{
        static const std::string NAME;
        int duration;
    public:
        SlownessEffect():duration(SLOWNESS_DURATION){}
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