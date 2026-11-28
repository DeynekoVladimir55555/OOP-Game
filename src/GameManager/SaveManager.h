#ifndef SAVE_MANAGER_H
#define SAVE_MANAGER_H
#include <string>
#include "IGame.h"

namespace Game{
    static const std::string SAVE_EXTENSION = ".json";

    class SaveManager{
        std::string folder_path;

        SaveManager(std::string folder_path):folder_path(folder_path){};
        ~SaveManager() = default;
        std::filesystem::path set_extension(std::filesystem::path path) const;
    public:
        SaveManager(const SaveManager&) = delete;
        SaveManager& operator=(const SaveManager&) = delete;
        static SaveManager& get_instance(std::string folder_path);

        void save(const IGame* level, const std::string& file_name) const;
        IGame* load(const std::string& file_name) const;
    };

    inline SaveManager& save = SaveManager::get_instance("saves");
}

#endif