#include <nlohmann/json.hpp>
#include "EasyDifficulty.h"
#include "../IOSystem/OutputSystem.h"

namespace Game{
    std::string EasyDifficulty::get_name() const{
        return EASY_DIFFICULTY_NAME;
    }

    void EasyDifficulty::init(){
        out.print_msg("Easy level has no difficulties");
    }

    bool EasyDifficulty::twise_ability() const{
        return f_twise_ability;
    }

    bool EasyDifficulty::random_effect() const{
        return f_random_status;
    }

    bool EasyDifficulty::save_effects() const{
        return f_save_status;
    }

    bool EasyDifficulty::upgrade_abilities() const{
        return f_upgrade_abilities;
    }

    nlohmann::json EasyDifficulty::serialize() const{
        nlohmann::json j;
        j["name"] = EASY_DIFFICULTY_NAME;
        j["twise_ability"] = f_twise_ability;
        j["random_status"] = f_random_status;
        j["save_status"] = f_save_status;
        j["upgrade_abilities"] = f_upgrade_abilities;
        return j;
    }

    void EasyDifficulty::deserialize(const nlohmann::json& j){
        if (j.at("name") != EASY_DIFFICULTY_NAME){
            return;
        }

        f_twise_ability = j.at("twise_ability");
        f_random_status = j.at("random_status");
        f_save_status = j.at("save_status");
        f_upgrade_abilities = j.at("upgrade_abilities");
    }
}