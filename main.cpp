#include "src/Level/Level.h"
#include "src/Loggers/Logger.h"
#include "src/Loggers/FileLogger.h"

using namespace Game;
using namespace Utils;


int main(){
    Utils::Logger* logger = new Utils::FileLogger();
    
    Level* level = new Level();
    level->init(logger);

    

    return 0;
}