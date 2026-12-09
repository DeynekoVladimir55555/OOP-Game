#include <vector>
#include <random>
#include <algorithm>
#include <nlohmann/json.hpp>
#include "Bot.h"
#include "../../Units/Abilities/MoveAbility.h"
#include "../../Units/Abilities/AttackAbility.h"
#include "../../Units/Abilities/HelpAbility.h"
#include "../../Units/Abilities/HealAbility.h"
#include "../../Units/Abilities/TeleportAbility.h"
#include "../../Loggers/LoggerSystem.h"
#include "../../GameManager/IOSystem/OutputSystem.h"

namespace Game{
    Bot::Bot(){
        this->rand = Randomizer();
    }

    Bot::~Bot(){
        for (int i = 0; i < units.size(); i++){
            delete units[i];
        }
    }

    void Bot::init(int team_id, Cell2D** cells, int count, Radar2D* radar){
        this->radar = radar;
        Player::init(team_id, 0, AI);

        for (int i = 0; i < count; i++){
            Robot* unit = new Robot();
            std::vector<IAbility*> abils = std::vector<IAbility*>{new MoveAbility, new AttackAbility, new HelpAbility};
            if (rand.get_index(0, 1)){
                abils.push_back(new HealAbility);
                //std::cout << "Heal\n";
            }
            else{
                abils.push_back(new TeleportAbility);
                //std::cout << "Tp\n";
            }
            unit->init(team_id, 5, 100, 0, cells[i], AI, 5, abils);
            cells[i]->set_unit(unit);
            cells[i]->set_status(OCCUPATED);
            units.push_back(unit);

            //TESTING
            //IEffect* effect = new BurningEffect();
            //effect->apply(unit);
            //unit->add_effect(effect);
            //unit->heal(20);
        }
    }

    GameStatus Bot::make_turn(){
        out.print_msg("Bot turn");
        Utils::log.game_info_log("Bot turn");
        bool action = false;
        for (Robot* unit : units){
            if (unit->is_dead()){
                continue;
            }
            
            use_ability(unit);

            IAbility* ability = unit->find_ability("hit");
            if (ability){
                if (ability->apply(AttackArgs(unit, radar))){
                    action = true;
                    continue;
                }
            }

            ability = unit->find_ability("help");
            if (ability){
                if (ability->apply(HelpArgs(unit, radar))){
                    action = true;
                    continue;
                }
            }

            ability = unit->find_ability("move");
            if (ability){
                if (ability->apply(MoveArgs(unit, radar))){
                    action = true;
                    continue;
                }
            }
        }
        end_turn();
        if (action){
            return PLAYING;
        }
        return DEFEAT;
        
    }

    void Bot::end_turn(){
        for (Robot* unit : units){
            unit->update_effects();
            unit->regen_energy(ENERGY_REGEN);
        }
    }

    bool Bot::make_factory_turn(const std::vector<Factory*>& factories){
        for (Factory* factory : factories){
            Robot* unit = factory->spawn();
            if (unit){
                add_unit(unit);
            }
        }
        return false;
    }

    bool Bot::move(Robot* unit){
        std::vector<Cell2D*> cells = {unit->get_cell()};
        std::vector<Cell2D*> targets = radar->targets(cells, FREE);

        if (!targets.size()){
            return false;
        }

        size_t index = rand.get_index(0, targets.size() - 1);
        ActionDirection direction = unit->get_cell()->get_direction(targets.at(index));

        if (unit->move(direction)){
            out.print_msg("Bot moved");
            return true;
        }
        return false;
    }

    bool Bot::attack(Robot* unit, Robot* target){
        out.print_msg("Bot attacked");
        target->hitted(unit->get_attack());
        return true;
    }

    bool Bot::heal(Robot* unit, Robot* target){
        if (target->heal(unit->get_attack())){
            out.print_msg("Bot healed");
            return true;
        }
        else {
            return move(unit);
        }
        return false;
    }

    PlayerType Bot::get_player_type(){
        return AI;
    }

    void Bot::add_unit(Robot* robot){
        robot->set_team(team_id);
        robot->add_ability(new MoveAbility);
        robot->add_ability(new AttackAbility);
        robot->add_ability(new HelpAbility);
        if (rand.get_float(0, 1) < 0.5f){
            robot->add_ability(new TeleportAbility);
        }
        else{
            robot->add_ability(new HealAbility);
        }
        this->units.push_back(robot);

        Utils::log.info_log("Bot added unit");
    }

    std::vector<Robot*> Bot::get_units() const{
        return this->units;
    }

    void Bot::use_ability(Robot* unit){
        if (unit->hp_procent() < 0.5){
            IAbility* ability = unit->find_ability("heal");
            if (ability){
                ability->apply(HealArgs(unit));
                return;
            }
            ability = unit->find_ability("tp");
            if (ability){
                ability->apply(TeleportArgs(unit, radar));
                return;
            }
        }
    }

    void Bot::clear_effects(){
        for (Robot* unit : units){
            unit->clear_effects();
        }
    }

    void Bot::reset_energy(){
        for (Robot* unit : units){
            unit->reset_energy();
        }
    }

    nlohmann::json Bot::serialize() const{
        nlohmann::json j = Player::serialize();
        
        j["units"] = nlohmann::json::array();
        for (Robot* unit : units){
            j["units"].push_back(unit->serialize());
        }
        return j;
        
    }

    void Bot::deserialize(const nlohmann::json& j, Map2D* map){
        Player::deserialize(j);

        for (auto unit_json : j.at("units")){
            Robot* unit = new Robot();
            unit->deserialize(unit_json, map);
            units.push_back(unit);
        }
    }
}