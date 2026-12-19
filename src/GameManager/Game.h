#ifndef GAME_H
#define GAME_H
#include <type_traits>
#include <nlohmann/json.hpp>
#include "IGame.h"
#include "../../Constants.h"
#include "../Level/Team/Team.h"
#include "../Level/Team/Human.h"
#include "../Level/Level.h"
#include "GameContext/IGameDifficulty.h"
#include "GameContext/GameContext.h"

namespace Game{
    inline static const int MAIN_TEAM_ID = 0;
    inline static const int BASE_LEVEL_COUNT = -1;
    NLOHMANN_JSON_SERIALIZE_ENUM(GameStatus, {
            {PLAYING, "PLAYING"},
            {DEFEAT, "DEFEAT"},
            {VICTORY, "VICTORY"},
            {EXITED, "EXITED"}
    })
    
    template <typename T>
    class Game : public IGame{
        static_assert(!std::is_abstract_v<T>,
            "T must not be a abstract class");
        
        T level_provider;
        Team* main_team;
        Level* level;
        GameStatus status;
    public:
        Game(int level_count):main_team(nullptr),level_provider(level_count),level(nullptr),status(PLAYING){}

        ~Game(){
            clear_level();
        }

        Level* get_level() const override{
            return level;
        }

        bool start_new() override{
            Level* new_level = level_provider.next_level(main_team);
            if (new_level){
                clear_level();
                level = new_level;
                main_team = level->find_team(level_provider.get_main_team());
                if (!context.get_difficulty()->save_effects()){
                    main_team->clear_effects();
                }
                main_team->reset_energy();
                return true;
            }

            return false;
        }

        void clear_level(){
            if (level){
                delete level;
                level = nullptr;
            }
        }
        
        GameStatus run() override{
            GameStatus status = EXITED;
            do{
                status = level->start();

                if (main_team->is_dead()){
                    return DEFEAT;
                }

                if (status == ENDED){
                    if (level_provider.has_next_level()){
                        if (!start_new()){
                            return ERROR;
                        };
                        continue;
                    }

                return VICTORY;
                }
            }
            while (status != EXITED);

            return EXITED;
        }

        nlohmann::json serialize() const override{
            nlohmann::json j;
            j["name"] = level_provider.get_name();
            j["main_team"] = main_team->get_id();
            j["status"] = EXITED;
            j["provider"] = level_provider.serialize();
            j["level"] = level->serialize();

            j["context"] = context.save_difficulty();
            return j;
        }

        void deserialize(const nlohmann::json& j) override{
            level = new Level();
            level->deserialize(j.at("level"));

            level_provider = T(BASE_LEVEL_COUNT);
            level_provider.deserialize(j.at("provider"));

            status = j.at("status");
            main_team = level->find_team(j.at("main_team"));

            context.load_difficulty(j.at("context"));
        }
    };
}

#endif