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
        human->init(0, 2, logger, map->get_cell(2, 1));
        team1->add_player(human);

        Bot* bot = new Bot();
        Cell2D** cells = new Cell2D*[2];
        for (int i = 0; i < 2; i++){
            cells[i] = map->get_cell(i, i + 1);
        }
        bot->init(1, logger, cells, 2);
        team2->add_player(bot);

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
        render();
        int losers;
        do {
            losers = 0;
            for (int i = 0; i < teams.size(); i++){
                map->reset_visibility();
                losers += teams[i]->make_turn() ? 0 : 1;
                render();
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