#ifndef FILE_LEVEL_PROVIDER_H
#define FILE_LEVEL_PROVIDER_H
#include <vector>
#include <string>
#include "ILevelProvider.h"

namespace Game{
    class Team;
    const std::vector<std::string> LEVELS = {
        "lvl1"
    };

    class FileLevelProvider : public ILevelProvider{
        std::vector<std::string> levels;
        int level_index;
    public:
        FileLevelProvider():levels(LEVELS), level_index(0){};
        FileLevelProvider(const std::vector<std::string>& levels):levels(levels),level_index(0){}    

        Level* next_level(Team* player) override;
        bool has_next_level() override;
    };
}

#endif