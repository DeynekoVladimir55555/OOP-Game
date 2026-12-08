#include <nlohmann/json.hpp>
#include "GameContext.h"
#include "IGameDifficulty.h"
#include "DifficultyFactory.h"
#include "../IOSystem/OutputSystem.h"
#include "../../Loggers/LoggerSystem.h"

namespace Game{
    void GameContext::clear_difficulty(){
        if (difficulty){
            delete difficulty;
        }
    }

    GameContext& GameContext::get_instance(){
        static GameContext instance;
        return instance;
    }

    void GameContext::set_difficulty(IGameDifficulty* difficulty){
        if (!difficulty){
            return;
        }

        clear_difficulty();
        this->difficulty = difficulty;
        difficulty->init();
        Utils::log.info_log("Set difficulty: " + difficulty->get_name());
    }

    IGameDifficulty* GameContext::get_difficulty() const{
        return difficulty;
    }

    nlohmann::json GameContext::save_difficulty(){
        return difficulty->serialize();
    }

    void GameContext::load_difficulty(const nlohmann::json& j){
        try{
            IGameDifficulty* new_diff = DifficultyFactory::create(j.at("name"));
            if (new_diff){
                clear_difficulty();
                difficulty = new_diff;
                difficulty->deserialize(j);
                return;
            }
            throw std::invalid_argument("Incorrect difficulty name");
        }
        catch (const std::exception& e){
            Utils::log.err_log(e.what());
            out.print_msg("Error loading difficulty");
        }
    }
}