#include <string>
#include <vector>
#include <algorithm>
#include <nlohmann/json.hpp>
#include "Human.h"
#include "../../GameManager/IOSystem/OutputSystem.h"
#include "../../GameManager/GameContext/GameContext.h"
#include "../../GameManager/GameContext/IGameDifficulty.h"
#include "../../Randomizer.h"
#include "../Map/EffectFactory.h"
#include "../../Units/Inventory/InventoryAbility.h"
#include "../../Units/Abilities/AbilityArgs.h"
#include "../../Units/Abilities/AttackAbility.h"
#include "../../Units/Abilities/HealAbility.h"
#include "../../Units/Abilities/TeleportAbility.h"
#include "../../Units/Abilities/FarAttackAbility.h"
#include "../../Units/Abilities/RoundAttackAbility.h"
#include "../../Units/Abilities/MoveAbility.h"
#include "../../Units/Abilities/AttackAbility.h"
#include "../Map/BurningEffect.h"
#include "../Map/SlownessEffect.h"
#include "../Map/ShieldEffect.h"
#include "../Map/ItemAddEffect.h"
#include "../Map/OverloadEffect.h"
#include "../../Loggers/LoggerSystem.h"

namespace Game{
    Human::Human(){
    }

    Human::~Human(){
        delete unit;
    }

    void Human::init(int team_id, int visible_distance,Cell2D* cell, Radar2D* radar){
        this->radar = radar;
        cell->set_visibility(VISIBLE);
        Player::init(team_id, visible_distance, HUMAN);
        is_dead = false;
        
        unit = new Robot();
        IAbility* inv = new InventoryAbility;
        std::vector<IAbility*> abils = std::vector<IAbility*>{
            new MoveAbility,
            new AttackAbility,
            inv};
        unit->init(team_id, 20, 20, 2, cell, HUMAN, 3, abils);
        cell->set_status(OCCUPATED);

        //inv->apply(InventoryArgs(unit, ADD, new InventoryItem("heal", 10)));
        //inv->apply(InventoryArgs(unit, ADD, new InventoryItem("energy", 10)));
        //inv->apply(InventoryArgs(unit, ADD, new InventoryItem("dmgbuff", 10)));
        //inv->apply(InventoryArgs(unit, USE, "heal"));

        add_abil();
    }

    GameStatus Human::make_turn(){
        //while (true){add_abil();}

        Utils::log.game_info_log("Human turn");
        if (is_dead || unit->is_dead()){
            return DEFEAT;
        }

        bool action = false;
        Utils::render.render_map();
        while (!action){
            CommandId com = input.read_command(unit->get_cell()->get_position());
            while (com != MOVE && com != ATTACK){
                
                if (com == TELEPORT){
                    Cell2D* pos = radar->get_cell(input.get_pos());
                    action = execute_ability("tp", TeleportArgs(unit, pos));
                }
                else if (com == HEAL){
                    action = execute_ability("heal", HealArgs(unit));
                }
                else if (com == FAR_ATTACK){
                    Cell2D* pos = radar->get_cell(input.get_pos());
                    action = execute_ability("fh", FarAttackArgs(unit, pos));
                }
                else if (com == ROUND_ATTACK){
                    action = execute_ability("rh", RoundAttackArgs(unit, radar));
                }
                else if (com == INVENTORY){
                    std::string name = input.get_inv();
                    if (name == "print"){
                        action = execute_ability("inventory", InventoryArgs(unit, PRINT, nullptr));
                    }
                    else{
                        action = execute_ability("inventory", InventoryArgs(unit, USE, name));
                    }
                }
                else if (com == SKIP){
                    action = true;
                    break;
                }
                else if (com == EXIT){
                    return EXITED;
                }
                
                Utils::render.render_map();
                com = input.read_command(unit->get_cell()->get_position());
            }

            if (com == MOVE){
                ActionDirection direction = input.get_direction();
                action = execute_ability("move", MoveArgs(unit, direction));
            }
            else if (com == ATTACK){
                ActionDirection direction = input.get_direction();
                action = execute_ability("hit", AttackArgs(unit, direction));
            }
        }

        unit->regen_energy(ENERGY_REGEN);
        unit->update_effects();
        
        if (context.get_difficulty()->random_effect()){
            out.print_msg("Got random effect");
            apply_random_effect();
        }

        if (action){
            return PLAYING;
        }
        return DEFEAT;
    }

    bool Human::make_factory_turn(const std::vector<Factory*>& factories){
        return false;
    }

    PlayerType Human::get_player_type(){
        return HUMAN;
    }

    std::vector<Robot*> Human::get_units() const{
        return std::vector<Robot*>{this->unit};
    }

    bool Human::add_abil(){
        bool added = false;

        if (!context.get_difficulty()->upgrade_abilities()){
            out.print_msg({
                "Abilities could not be upgraded",
                "If you choose one you have this will be skipped"
            }, "\n", "\n\n");
        }

        while (!added){
            CommandId new_abil = input.choose_ability(unit->get_abilities());
            std::string name;
            BaseAbility* new_ability;

            switch(new_abil){
                case HEAL:
                    name = "heal";
                    new_ability = new HealAbility;
                break;
                case TELEPORT:
                    name = "tp";
                    new_ability = new TeleportAbility;
                break;
                case ROUND_ATTACK:
                    name = "rh";
                    new_ability = new RoundAttackAbility;
                break;
                case FAR_ATTACK:
                    name = "fh";
                    new_ability = new FarAttackAbility;
                break;
            }

            IAbility* ability = unit->find_ability(name);
            if (ability){
                delete new_ability;
                if (!context.get_difficulty()->upgrade_abilities()){
                    return false;
                }
                added =  ability->level_up();
                continue;
            }

            unit->add_ability(new_ability);
            added = true;
        }
        return added;
    }

    bool Human::execute_ability(const std::string name, const AbilityArgs& args){
        IAbility* ability =  unit->find_ability(name);
        if (ability){
            if (unit->increase_exp(ability->get_experience())){
                add_abil();
            }
            return ability->apply(args);
        }
        out.print_msg("Could not run ability");
        return false;
    }

    void Human::apply_random_effect(){
        static const std::vector<std::string> all_effects = {
            SLOWNESS_EFFECT_NAME,
            BURNING_EFFECT_NAME,
            OVERLOAD_EFFECT_NAME,
            ADD_ITEM_EFFECT_NAME,
            SHIELD_EFFECT_NAME
        };

        Randomizer r;
        EffectFactory::create(all_effects[r.get_index(0, all_effects.size() - 1)])->apply(unit);
    }

    void Human::clear_effects(){
        unit->clear_effects();
    }

    void Human::reset_energy(){
        unit->reset_energy();
    }

    nlohmann::json Human::serialize() const{
        nlohmann::json j = Player::serialize();
        j["unit"] = unit->serialize();
        j["dead"] = is_dead;
        return j;
    }

    void Human::deserialize(const nlohmann::json& j, Map2D* map){
        Player::deserialize(j);
        unit = new Robot();
        unit->deserialize(j.at("unit"), map);
        is_dead = j.at("dead");
    }
}