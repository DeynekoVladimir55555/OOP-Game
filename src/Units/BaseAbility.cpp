#include <iostream>
#include "BaseAbility.h"

namespace Game{
    BaseAbility::BaseAbility(std::string name, int level, int max_level){
        this->name = name;
        this->level = level;
        this->max_level = max_level;
    }

    std::string BaseAbility::get_name() const{
        return name;
    }

    bool BaseAbility::level_up(){
        if (max_level == -1){
            level++;
            return true;
        }

        if (level == max_level){
            std::cout << "Ability is already on its max level\n";
            return false;
        }

        level++;
        return true;
    }

    int BaseAbility::get_level() const{
        return level;
    }

    int BaseAbility::get_max_level() const{
        return max_level;
    }
}