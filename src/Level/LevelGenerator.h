#ifndef LEVEL_GENERATOR_H
#define LEVEL_GENERATOR_H
#include "MapGenerator.h"

namespace Game{
    class Level;
    class Team;
    class Map2D;
    class Cell2D;
    class Robot;
    class Player;
    class Randomizer;
    class Factory;
    class Radar2D;

    struct LevelGenParams{
        int teams;
        Team* main_team;
        int difficulty;
    };

    struct LevelData{
        Level* level;
        int main_team;
    };

    inline static const int PLAYER_TEAM_BOT_COUNT = 0;
    inline static const int TEAM_BOT_COUNT = 1;
    inline static const int MAX_FABRICS_COUNT = 1;
    inline static const float BASE_CHANCE_ROBOT = 0.2f;
    inline static const float MAX_CHANCE_ROBOT = 0.4f;
    inline static const float DIFFICULTY_ROBOT_CHANCE = 0.02f;
    inline static const int MIN_VISIBLE_DISTANCE = 2;
    inline static const int MAX_VISIBLE_DISTANCE = 4;
    inline static const int SPAWN_ATTEMPTS = 10;
    inline static const int MIN_FACTORY_TURN = 10;
    inline static const int MAX_FACTORY_TURN = 30;

    class LevelGenerator{
        MapGenerator* map_gen;
        Randomizer* rand;
        Radar2D* radar;
        std::vector<Factory*> factories;
        int factory_index;
        int robot_count;

        Team* generate_team(Map2D* map, int humans, int robots, int difficulty);
        Player* generate_human(Map2D* map, int difficulty, int team_id);
        Player* generate_bot(Map2D* map, int robots, int difficulty, int team_id);
        Robot* generate_robot(Cell2D* pos, int difficulty);
        std::vector<Factory*> create_factories(Map2D* map,
                                                    const std::vector<Position2D>& poses,
                                                    int difficulty,
                                                    Radar2D* radar);
        
        void init_main_team(Team* team, Map2D* map);
        int get_robot_count(int teams, MapSize2D size, int difficulty);
    public:
        LevelGenerator();    

        LevelData generate_level(const LevelGenParams& params);
    };
}

#endif