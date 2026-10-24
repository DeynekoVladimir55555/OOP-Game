#ifndef LOGGER_H
#define LOGGER_H
#include <string>

namespace Utils{
    class Logger{
        public:
            virtual ~Logger() = default;

            virtual void write(std::string text) = 0;
            virtual void write_line(std::string text) = 0;
    };
}
#endif