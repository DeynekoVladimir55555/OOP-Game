#include <algorithm>
#include "LevelGenerator.h"
#include "Level.h"
#include "Team/Team.h"
#include "Team/Human.h"
#include "Team/Bot.h"
#include "Map/Radar2D.h"
#include "../Loggers/LoggerSystem.h"

namespace Game{
    LevelGenerator::LevelGenerator(){
        rand = new Randomizer();
        map_gen = new MapGenerator(rand);
        radar = nullptr;
    }

    Team* LevelGenerator::generate_team(Map2D* map, int humans, int bots, int difficulty){
        Team* team = new Team();
        team->init(map);
        
        for (int i = 0; i < humans; i++){
            team->add_player(generate_human(map, difficulty, team->get_id()));
        }

        for (int i = 0; i < bots; i++){
            team->add_player(generate_bot(map, robot_count, difficulty, team->get_id()));
        }

        return team;
    }

    int LevelGenerator::get_robot_count(int teams, MapSize2D size, int difficulty){
        int cells = size.cols * size.lines;
        int all_robots = (int)(cells * std::clamp(BASE_CHANCE_ROBOT + difficulty * DIFFICULTY_ROBOT_CHANCE, BASE_CHANCE_ROBOT, MAX_CHANCE_ROBOT));
        return all_robots / (teams - 1);
    }

    Player* LevelGenerator::generate_human(Map2D* map, int difficulty, int team_id){
        Human* human = new Human();
        int visible_distance = rand->get_index(MIN_VISIBLE_DISTANCE, MAX_VISIBLE_DISTANCE);
        std::vector<Cell2D*> cells = radar->far_targets(map->get_cell(0, 0), 0, map->get_size().lines, FREE);
        human->init(team_id, visible_distance, cells[rand->get_index(0, cells.size() - 1)], radar);
        return human;
    }

    Player* LevelGenerator::generate_bot(Map2D* map, int robots, int difficulty, int team_id){
        Bot* bot = new Bot();
        bot->init(team_id, nullptr, 0, radar);
        for (int i = 0; i < robots; i++){
            for (int j = 0; j < SPAWN_ATTEMPTS; j++){
                int x = rand->get_index(0, map->get_size().lines - 1);
                int y = rand->get_index(0, map->get_size().cols - 1);
                Robot* unit = generate_robot(map->get_cell(x, y), difficulty);
                if (unit){
                    bot->add_unit(unit);
                    break;
                }
            }
        }

        return bot;
    }

    Robot* LevelGenerator::generate_robot(Cell2D* pos, int difficulty){
        if (!pos || !pos->get_status() == FREE){
            return nullptr;
        }
        Robot* robot = new Robot();
        robot->init(
            0,
            rand->get_index(difficulty + 1, difficulty * 10 + 1),
            rand->get_index(difficulty / 10 + 1, difficulty + 1),
            rand->get_index(difficulty / 100 + 1, difficulty + 1),
            pos,
            AI,
            difficulty * 10,
            {}
        );

        return robot;
    }

    std::vector<Factory*> LevelGenerator::create_factories(Map2D* map,
                                                                const std::vector<Position2D>& poses,
                                                                int difficulty,
                                                                Radar2D* radar){
        std::vector<Factory*> factories = std::vector<Factory*>();
        for (Position2D pos : poses){
            Factory* factory = new Factory(radar);
            int turn = rand->get_index(MIN_FACTORY_TURN, MAX_FACTORY_TURN);
            factory->init(map->get_cell(pos.y, pos.x), nullptr, turn, -1);
            factories.push_back(factory);
        }

        return factories;
    }

    LevelData LevelGenerator::generate_level(const LevelGenParams& params){
        Utils::log.info_log("Generating level");
        MapSize2D size = {rand->get_index(MIN_MAP_SIZE, MAX_MAP_SIZE), rand->get_index(MIN_MAP_SIZE, MAX_MAP_SIZE)};
        GeneratedMap gen_map = map_gen->generate_map(size,
                                                    MapGenParams(params.difficulty,
                                                                rand->get_index(0, MAX_FABRICS_COUNT)
                                                            )
                                                    );
        
        robot_count = get_robot_count(params.teams, size, params.difficulty);
        radar = new Radar2D(gen_map.map);
        Utils::render.set_map(gen_map.map);

        std::vector<Team*> teams;

        int main_team = -1;
        if (params.main_team != nullptr){
            main_team = params.main_team->get_id();
            init_main_team(params.main_team, gen_map.map);
            teams.push_back(params.main_team);
        }
        else{
            teams.push_back(generate_team(gen_map.map, 1, 0, params.difficulty));
            main_team = teams[0]->get_id();
        }

        for (int i = 0; i < params.teams - 1; i++){
            Team* team = generate_team(gen_map.map, 0, 1, params.difficulty);
            teams.push_back(team);
        }

        for (Factory* factory : create_factories(gen_map.map, gen_map.fabric_poses, params.difficulty, radar)){
            teams[rand->get_index(1, params.teams - 1)]->add_factory(factory);
        }

        Level* level = new Level();
        level->init();
        for (Team* team : teams){
            level->add_team(team);
        }
        level->set_map(gen_map.map);

        return {level, main_team};
    }

    void LevelGenerator::init_main_team(Team* team, Map2D* map){
        Player* player = team->get_player(0);

        for (Robot* unit : player->get_units()){
            std::vector<Cell2D*> cells = radar->far_targets(map->get_cell(0, 0), 0, map->get_size().cols, FREE);
            unit->set_cell(cells[rand->get_index(0, cells.size() - 1)]);
        }

        
    }
}