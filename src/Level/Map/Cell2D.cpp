#include <nlohmann/json.hpp>
#include "Cell2D.h"
#include "IEffect.h"
#include "EffectFactory.h"
#include "../../Loggers/LoggerSystem.h"

namespace Game{
    Cell2D::Cell2D(){
        rand = new Randomizer();
    }

    Cell2D::~Cell2D(){
        delete rand;
    }

    void Cell2D::init(int x, int y){
        this->pos = Position2D{x, y};
        this->up_cell = nullptr;
        this->right_cell = nullptr;
        this->down_cell = nullptr;
        this->left_cell = nullptr;
        this->status = FREE;
        this->passability = 1;
        this->visibility = BASE_VISIBLE_STATUS;
    }

    void Cell2D::set_siblings(Cell2D* up, Cell2D* right, Cell2D* down, Cell2D* left){
        up_cell = up;
        right_cell = right;
        down_cell = down;
        left_cell = left;
    }

    Cell2D* Cell2D::get_sibling(ActionDirection direction){
        switch (direction){
            case UP:
                return up_cell;
            break;
            case DOWN:
                return down_cell;
            break;
            case LEFT:
                return left_cell;
            break;
            case RIGHT:
                return right_cell;
            break;
        }
        return nullptr;
    }

    ActionDirection Cell2D::get_direction(Cell2D* cell){
        if (cell == this->up_cell){
            return UP;
        }
        else if (cell == this->down_cell){
            return DOWN;
        }
        else if (cell == this->right_cell){
            return RIGHT;
        }
        else if (cell == this->left_cell){
            return LEFT;
        }
        return NONE;
    }

    void Cell2D::set_status(CellStatus new_stat){
        status = new_stat;
    }

    CellStatus Cell2D::get_status(){
        return status;
    }

    void Cell2D::set_unit(Robot* unit){
        this->unit = unit;
        if (unit && effects.size()){
            int index = rand->get_index(0, effects.size() - 1);
            IEffect* effect = effects[index];
            if (effect->apply(unit)){
                effects.erase(effects.begin() + index);
            }
        }

        status = !unit ? FREE: OCCUPATED;
        Utils::log.game_info_log("Unit setted at " + std::to_string(pos.x + 1) + "," + std::to_string(pos.y + 1));
    }

    Robot* Cell2D::get_unit(){
        return unit;
    }

    size_t Cell2D::get_passability(){
        return this->passability;
    }

    void Cell2D::set_visibility(VisibleStatus status){
        this->visibility = status;
    }

    VisibleStatus Cell2D::get_visibility() const{
        return this->visibility;
    }

    Position2D Cell2D::get_position() const{
        return this->pos;
    }

    void Cell2D::add_effect(IEffect* effect){
        effects.push_back(effect);
    }

    void Cell2D::set_passability(int value){
        if (value > 0){
            passability = value;
        }
    }

    NLOHMANN_JSON_SERIALIZE_ENUM(CellStatus, {
        {FREE, "FREE"},
        {BLOCKED, "BLOCKED"},
        {OCCUPATED, "OCCUPATED"},
        {BUILDING, "BUILDING"}
    })
    NLOHMANN_JSON_SERIALIZE_ENUM(VisibleStatus, {
        {VISIBLE, "VISIBLE"},
        {PARTICULLARY, "PARTICULLARY"},
        {INVISIBLE, "INVISIBLE"}
    })

    nlohmann::json Cell2D::serialize() const{
        nlohmann::json j;
        j["x"] = pos.x;
        j["y"] = pos.y;
        j["status"] = status;
        j["passability"] = passability;
        j["visibility"] = visibility;

        j["effects"] = nlohmann::json::array();
        for (const IEffect* effect : effects){
            if (effect){
                j["effects"].push_back(effect->serialize());
            }
        }
        return j;
    }

    void Cell2D::deserialize(const nlohmann::json& j){
        status = j.value("status", FREE);
        passability = j.value("passability", 0);
        visibility = j.value("visibility", VISIBLE);

        if (j["effects"].is_array()){
            for (auto effect_json : j["effects"]){
                IEffect* effect = EffectFactory::create(effect_json.at("name"));
                if (effect){
                    effect->deserialize(effect_json);
                    effects.push_back(effect);
                }
            }
        }
    }
}