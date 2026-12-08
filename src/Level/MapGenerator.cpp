#include <algorithm>
#include "MapGenerator.h"
#include "Map/BurningEffect.h"
#include "Map/OverloadEffect.h"
#include "Map/ShieldEffect.h"
#include "Map/SlownessEffect.h"
#include "Map/ItemAddEffect.h"
#include "Map/EffectFactory.h"
#include "../Loggers/LoggerSystem.h"

namespace Game{
    const std::vector<std::string> MapGenerator::allowed_effects = {
        OVERLOAD_EFFECT_NAME,
        SHIELD_EFFECT_NAME,
        SLOWNESS_EFFECT_NAME,
        ADD_ITEM_EFFECT_NAME,
        BURNING_EFFECT_NAME
    };

    MapGenerator::MapGenerator(Randomizer* rand){
        this->rand = rand;
    }

    MapGenerator::~MapGenerator(){

    }

    GeneratedMap MapGenerator::generate_map(const MapSize2D& size, const MapGenParams& params) const{
        Utils::log.info_log("Generating map");
        Map2D* map = new Map2D();
        map->init(DECART, size, true);
        auto fabric_poses = generate_fabrics(map, params.fabrics_count);
        float chance = std::clamp(BASE_CHANCE + params.difficulty * DIFFICULTY_COEFF, MIN_CHANCE, MAX_CHANCE);

        for (int i = 0; i < size.lines; i++){
            for (int j = 0; j < size.cols; j++){
                generate_cell(map->get_cell(i, j), params.difficulty, chance);
            }
        }
        return {map, fabric_poses};
    }   

    void MapGenerator::generate_cell(Cell2D* cell, int difficulty, float chance) const{
        if (cell->get_status() == BUILDING){
            return;
        }

        if (rand->get_float(0, 1) < chance){
            cell->set_status(BLOCKED);
            return;
        }

        cell->set_passability(rand->get_index(1, difficulty + 5));
        add_effect(cell, chance);
    }

    void MapGenerator::add_effect(Cell2D* target, float chance) const{
        if (rand->get_float(0, 1) < chance){
            int index = rand->get_index(0, allowed_effects.size() - 1);
            IEffect* effect = EffectFactory::create(allowed_effects[index]);
            if (effect){
                target->add_effect(effect);
                add_effect(target, chance / 2);
            }
        }
    }

    std::vector<Position2D> MapGenerator::generate_fabrics(Map2D* map, int fabrics_count) const{
        std::vector<Position2D> poses;

        for (int i = 0; i < fabrics_count; i++){
            for (int j = 0; j < PLACE_ATTEMPTS; j++){
                int y = rand->get_index(0, map->get_size().lines - 1);
                int x = rand->get_index(0, map->get_size().cols - 1);
                if (place_factory(map->get_cell(y, x))){
                    poses.push_back(map->get_cell(y, x)->get_position());
                    break;
                }
            }
        }
        return poses;
    }

    bool MapGenerator::place_factory(Cell2D* cell) const{
        if (cell && cell->get_status() == FREE){
            if (cell->get_sibling(DOWN) && cell->get_sibling(RIGHT) &&
                cell->get_sibling(DOWN)->get_status() == FREE &&
                cell->get_sibling(RIGHT)->get_status() == FREE){
                if (cell->get_sibling(RIGHT)->get_sibling(DOWN) && cell->get_sibling(RIGHT)->get_sibling(DOWN)->get_status() == FREE){
                    cell->get_sibling(RIGHT)->get_sibling(DOWN)->set_status(BUILDING);
                }
                else{
                    return false;
                }
                cell->get_sibling(DOWN)->set_status(BUILDING);
                cell->get_sibling(RIGHT)->set_status(BUILDING);
            }
            else{
                return false;
            }
            cell->set_status(BUILDING);
            return true;
        }
        return false;
    }
}