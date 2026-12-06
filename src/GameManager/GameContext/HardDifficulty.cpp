#include <nlohmann/json.hpp>
#include "HardDifficulty.h"
#include "../../Randomizer.h"

namespace Game{
    std::string HardDifficulty::get_name() const{
        return HARD_DIFFICULTY_NAME;
    }

    HardDifficulty::HardDifficulty(){
        Randomizer r;
        switch (r.get_index(0, 4)){
            case 0:
                f_twise_ability = false;
            break;

            case 1:
                f_random_status = true;
            break;

            case 2:
                f_save_status = true;
            break;

            case 3:
                f_upgrade_abilities = false;
            break;
        }
    }

    bool HardDifficulty::twise_ability() const{
        return f_twise_ability;
    }

    bool HardDifficulty::random_status() const{
        return f_random_status;
    }

    bool HardDifficulty::save_status() const{
        return f_save_status;
    }

    bool HardDifficulty::upgrade_abilities() const{
        return f_upgrade_abilities;
    }

    nlohmann::json HardDifficulty::serialize() const{
        nlohmann::json j;
        j["name"] = HARD_DIFFICULTY_NAME;
        j["twise_ability"] = f_twise_ability;
        j["random_status"] = f_random_status;
        j["save_status"] = f_save_status;
        j["upgrade_abilities"] = f_upgrade_abilities;
        return j;
    }

    void HardDifficulty::deserialize(const nlohmann::json& j){
        if (j.at("name") != HARD_DIFFICULTY_NAME){
            return;
        }

        f_twise_ability = j.at("twise_ability");
        f_random_status = j.at("random_status");
        f_save_status = j.at("save_status");
        f_upgrade_abilities = j.at("upgrade_abilities");
    }
}