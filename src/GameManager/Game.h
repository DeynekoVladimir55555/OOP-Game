#ifndef GAME_H
#define GAME_H
#include <type_traits>
#include <nlohmann/json.hpp>
#include "IGame.h"
#include "ILevelProvider.h"
#include "../../Constants.h"
#include "../Level/Team/Team.h"
#include "../Level/Team/Human.h"
#include "../Level/Level.h"

namespace Game{
    static const int MAIN_TEAM_ID = 0;
    static const int BASE_LEVEL_COUNT = -1;
    NLOHMANN_JSON_SERIALIZE_ENUM(GameStatus, {
            {PLAYING, "PLAYING"},
            {DEFEAT, "DEFEAT"},
            {VICTORY, "VICTORY"},
            {EXITED, "EXITED"}
    })
    
    template <typename T>
    class Game : public IGame{
        static_assert(std::is_base_of_v<ILevelProvider, T>,
            "T nust be a derived class of ILevelProvider");
        static_assert(!std::is_abstract_v<T>,
            "T must not be a abstract class");
        
        T* level_provider;
        Team* main_team;
        Level* level;
        GameStatus status = PLAYING;


    public:
        void init(int level_count){
            level_provider = new T(level_count);
            level = level_provider->next_level(main_team);
            main_team = level->find_team(MAIN_TEAM_ID);
        }

        void start_new() override{
            main_team = new Team;
            main_team->add_player(new Human);
            level = level_provider->next_level(main_team);
            level->start();
        }
        
        GameStatus run() override{

        }

        nlohmann::json serialize() const override{
            nlohmann::json j;
            j["main_team"] = main_team->get_id();
            j["status"] = EXITED;
            j["provider"] = level_provider->serialize();
            j["level"] = level->serialize();
            return j;
        }

        void deserialize(const nlohmann::json& j) override{
            level = new Level();
            level->deserialize(j.at("level"));

            level_provider = new T(BASE_LEVEL_COUNT);
            level_provider->deserialize(j.at("provider"));

            status = j.at("status");
            main_team = level->find_team(j.at("main_team"));
        }
    };
}

#endif