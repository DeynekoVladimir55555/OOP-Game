#ifndef FILE_LOGGER_H
#define FILE_LOGGER_H
#include <string>
#include "Logger.h"

namespace Utils{
    class FileLogger : public Utils::Logger{
        public:
            FileLogger();
            ~FileLogger();

            void write(std::string text) override;
            void write_line(std::string text) override;
    };
}
#endif