#include <iostream>
#include "FileLogger.h"
#include "../GameManager/IOSystem/OutputSystem.h"

namespace Utils{
    void FileLogger::open_file(){
        file = std::ofstream(file_name, std::ios::app);
    }

    void FileLogger::close_file(){
        if (file){
            file.close();
        }
    }

    bool FileLogger::log(const std::string& prefix, const std::string& info){
        open_file();
        
        if (!file){
            return false;
        }

        file << prefix << PREFIX_SEPARATOR << info << "\n";
        close_file();
        return true;
    }
}