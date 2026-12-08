#ifndef EASY_DIFFICULTY_H
#define EASY_DIFFICULTY_H
#include "IGameDifficulty.h"

namespace Game{
    inline static const std::string EASY_DIFFICULTY_NAME = "easy";

    class EasyDifficulty : public IGameDifficulty{
        bool f_twise_ability = true;
        bool f_random_status = false;
        bool f_save_status = false;
        bool f_upgrade_abilities = true;
    public:
        std::string get_name() const override;
        void init() override;

        bool twise_ability() const override;
        bool random_effect() const override;
        bool save_effects() const override;
        bool upgrade_abilities() const override;
        
        nlohmann::json serialize() const override;
        void deserialize(const nlohmann::json& j) override;
    };
}

#endif