#include <nlohmann/json.hpp>
#include "BaseAbility.h"
#include "../../GameManager/IOSystem/OutputSystem.h"
#include "../../Level/Map/IEffect.h"
#include "../Robot.h"
#include"../../GameManager/GameContext/GameContext.h"
#include "../../GameManager/GameContext/IGameDifficulty.h"
#include "../../Loggers/LoggerSystem.h"

namespace Game{
    BaseAbility::BaseAbility(std::string name, int level, int max_level, size_t experience){
        this->name = name;
        this->level = level;
        this->max_level = max_level;
        this->experience = experience;
    }

    std::string BaseAbility::get_name() const{
        return name;
    }

    bool BaseAbility::level_up(){
        if (level == max_level){
            Utils::log.game_err_log("Ability at max level");
            out.print_msg("Ability is already on its max level");
            return false;
        }

        level++;
        experience += 10;
        return true;
    }

    int BaseAbility::get_level() const{
        return level;
    }

    int BaseAbility::get_max_level() const{
        return max_level;
    }

    int BaseAbility::get_experience() const{
        return experience;
    }

    bool BaseAbility::check_apply(Robot* unit){
        IEffect* overload = unit->find_effect("overload");
        if (overload && overload->is_active()){
            Utils::log.game_err_log("Overload blocked ability");
            overload->stack(0);
            out.print_msg("Overload cleared");
            return false;
        }

        if (unit->get_ability_used()){
            if (!context.get_difficulty()->twise_ability()){
                unit->set_ability_used(true);
            }
            Utils::log.game_err_log("Limit of using ability");
            out.print_msg("Limit of using abilities in this turn");
            return false;
        }

        return true;
    }

    nlohmann::json BaseAbility::serialize() const{
        nlohmann::json j;
        j["name"] = name;
        j["level"] = level;

        return j;
    }

    void BaseAbility::deserialize(const nlohmann::json& j){
        name = j.at("name");
        level = j.at("level");
        if (level > max_level){
            level = max_level;
        }
    }
}