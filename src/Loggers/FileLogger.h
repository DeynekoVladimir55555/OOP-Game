#ifndef FILE_LOGGER_H
#define FILE_LOGGER_H
#include <string>
#include <fstream>

namespace Utils{
    inline const std::string PREFIX_SEPARATOR = ": ";

    class FileLogger{
        std::ofstream file;
        std::string file_name;

        void open_file();
        void close_file();
    public:
        FileLogger(std::string file_name):file_name(file_name){}
        bool log(const std::string& prefix, const std::string& info);
    };
}
#endif