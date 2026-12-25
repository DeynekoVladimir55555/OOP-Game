#ifndef OVERLOAD_EFFECT_H
#define OVERLOAD_EFFECT_H
#include "IEffect.h"

namespace Game{
    inline static const bool BASE_ACTIVE = true;
    inline static const std::string OVERLOAD_EFFECT_NAME = "overload";

    class OverloadEffect : public IEffect{
        static const std::string NAME;
        bool active;
    public:
        OverloadEffect():active(BASE_ACTIVE){}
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