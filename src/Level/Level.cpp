#include "Level.h"

namespace Game{
    Level::Level():map(nullptr){}

    Level::~Level(){}

    void Level::init(Utils::Logger* lg, Utils::Renderer* rd){
        Level::set_map(nullptr);
        logger = lg;
        renderer = rd;

        Team* team1 = new Team();
        Team* team2 = new Team();
        team1->init(logger);
        team2->init(logger);

        Human* human = new Human();
        human->init(0, 5, logger, map->get_cell(2, 1));
        team1->add_player(human);

        Bot* bot = new Bot();
        Cell2D** cells = new Cell2D*[2];
        for (int i = 0; i < 2; i++){
            cells[i] = map->get_cell(i, i + 1);
        }
        bot->init(1, logger, cells, 2);
        team2->add_player(bot);

        Factory* factory = new Factory();
        Robot* unit = new Robot();
        unit->init(2, 10, 10, 2, nullptr, AI, 2);
        factory->init(map->get_cell(3, 3), unit, 2, 1);
        team2->add_factory(factory);

        map->get_cell(0, 0)->set_status(BLOCKED);
        map->get_cell(2, 2)->set_status(BLOCKED);
/*
        bot = new Bot();
        bot->init(0, logger);
        team2->add_player(bot);

        bot = new Bot();
        bot->init(0, logger);
        team2->add_player(bot);*/

        teams.push_back(team1);
        teams.push_back(team2);
    }

    void Level::start(){
        int losers;
        do {
            render();
            map->reset_visibility();
            losers = 0;
            for (int i = 0; i < teams.size(); i++){
                losers += teams[i]->make_turn() ? 0 : 1;
            }
        }
        while (teams.size() - losers > 1);
        return;
    }

    void Level::set_map(Map2D* map){
        if (map){
            this->map = map;
            return;
        }
        this->map = new Map2D();
        this->map->init(DECART, 5, 5);
    }

    void Level::render(){
        renderer->render_map(map);
    }
}