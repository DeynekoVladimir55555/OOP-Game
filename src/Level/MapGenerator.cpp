#include "MapGenerator.h"
#include "BurningEffect.h"
#include "OverloadEffect.h"
#include "ShieldEffect.h"
#include "SlownessEffect.h"

namespace Game{
    const std::vector<std::string> MapGenerator::allowed_effects = {"burn", "overload", "shield", "slow"};

    MapGenerator::MapGenerator(Randomizer* rand){
        this->rand = rand;
    }

    MapGenerator::~MapGenerator(){

    }

    Map2D* MapGenerator::generate_map(const MapSize2D& size, const MapGenParams& params) const{
        Map2D* map = new Map2D();
        map->init(DECART, size, true);
        return nullptr;
    }   

    void MapGenerator::generate_cell(Cell2D* cell) const{

    }

    bool MapGenerator::add_effect(Cell2D* target, float chance) const{
        if (rand->get_float(0, 1) < chance){
            int index = rand->get_index(0, allowed_effects.size() - 1);
            IEffect* effect;
            if (allowed_effects[index] == "burn"){
                effect = new BurningEffect;
            }
            else if (allowed_effects[index] == "overload"){
                effect = new OverloadEffect;
            }
            else if (allowed_effects[index] == "shield"){
                effect = new ShieldEffect;
            }
            else if (allowed_effects[index] == "slow"){
                effect = new SlownessEffect;
            }
            target->add_effect(effect);
            return true;
        }
        return false;
    }
}