#include <iostream>
#include "FileLogger.h"

namespace Utils{
    FileLogger::FileLogger(){

    }

    FileLogger::~FileLogger(){
        
    }
    
    void FileLogger::write(std::string text){
        std::cout << text;
    }

    void FileLogger::write_line(std::string text){
        std::cout << text << '\n';
    }
}