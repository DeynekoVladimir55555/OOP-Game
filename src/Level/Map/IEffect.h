#ifndef EFFECT_H
#define EFFECT_H
#include <string>
#include <nlohmann/json_fwd.hpp>

namespace Game{
    class Robot;

    class IEffect{
    public:
        virtual ~IEffect() = default;
        virtual std::string get_name() const = 0;
        virtual bool apply(Robot* unit) = 0;
        virtual int stack(int stack_value) = 0;
        virtual void update() = 0;
        virtual bool is_active() const = 0;
        virtual nlohmann::json serialize() const = 0;
        virtual void deserialize(const nlohmann::json& j) = 0;
    };
}

#endif