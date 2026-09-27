#include "Level.h"

namespace Game{
    Level::Level():map(nullptr){}

    Level::~Level(){}

    void Level::init(Utils::Logger* lg){
        logger = lg;

        Team* team1 = new Team();
        Team* team2 = new Team();
        team1->init(logger);
        team2->init(logger);

        Human* human = new Human();
        human->init(0, logger);
        team1->add_player(human);

        Bot* bot = new Bot();
        bot->init(0, logger);
        team1->add_player(bot);

        bot = new Bot();
        bot->init(0, logger);
        team2->add_player(bot);

        bot = new Bot();
        bot->init(0, logger);
        team2->add_player(bot);

        teams.push_back(team1);
        teams.push_back(team2);
    }

    void Level::start(){
        int losers;
        do {
            losers = 0;
            
        }
        while (teams.size() - losers <= 1);

    }
}