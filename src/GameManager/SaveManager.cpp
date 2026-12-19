#include <fstream>
#include <filesystem>
#include <nlohmann/json.hpp>
#include "SaveManager.h"
#include "../Level/Level.h"
#include "IOSystem/OutputSystem.h"
#include "../Visualisation/RenderMap.h"
#include "FileLevelProvider.h"
#include "../Loggers/LoggerSystem.h"
#include "Game.h"
#include "GameFactory.h"

namespace Game{
    SaveManager& SaveManager::get_instance(std::string folder_path){
        static SaveManager instance(folder_path);
        return instance;
    }

    void SaveManager::save(const IGame* game, const std::string& filename) const{
        if (!game){
            return;
        }

        std::filesystem::path dir_path(folder_path);
        if (dir_path.empty()){
            out.print_msg("Saving in main directory banned!");
            return;
        }

        std::filesystem::path file_path = set_extension(dir_path / filename);
        if (!std::filesystem::exists(dir_path)){
            std::error_code ec;
            std::filesystem::create_directories(dir_path, ec);
            if (ec){
                Utils::log.err_log("Saving error: " + ec.message());
                out.print_msg({"Error occurred", ec.message()}, ": ");
                return;
            }
        }

        std::ofstream file(file_path);
        if (!file){
            Utils::log.err_log("No file found");
            out.print_msg("Error while oppening file");
            return;
        }

        try{
            nlohmann::json level_json = game->serialize();
            file << level_json.dump(4);
            out.print_msg("Saved successfully");
        }
        catch (const std::exception& e){
            Utils::log.err_log(e.what());
        }
        
        file.close();
    }

    IGame* SaveManager::load(const std::string& file_name) const{
        std::filesystem::path file_path = set_extension(std::filesystem::path(folder_path) / file_name);
        if (!std::filesystem::exists(file_path)){
            Utils::log.err_log("No file found");
            out.print_msg("Save file not found");
            return nullptr;
        }

        std::ifstream file(file_path);
        if (!file){
            Utils::log.err_log("File error");
            out.print_msg("Error while reading file");
            return nullptr;
        }

        nlohmann::json game_json;
        try{
            file >> game_json;
            file.close();
        }
        catch (const nlohmann::json::parse_error& e){
            Utils::log.err_log(e.what());
            out.print_msg("File is corrupted. Error while parsing");
            return nullptr;
        }

        IGame* game = GameFactory::create(game_json.at("name"), BASE_LEVEL_COUNT);
        game->deserialize(game_json);
        return game;
    }

    std::filesystem::path SaveManager::set_extension(std::filesystem::path path) const{
        path.replace_extension(SAVE_EXTENSION);
        return path;
    }
}