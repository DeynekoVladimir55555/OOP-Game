#ifndef OUTPUT_SYSTEM_H
#define OUTPUT_SYSTEM_H
#include <iostream>
#include <string>

namespace Game{
    class OutputSystem{
        std::ostream* out;

        OutputSystem(std::ostream& out):out(&out){}
        ~OutputSystem() = default;
    public:
        OutputSystem(const OutputSystem&) = delete;
        OutputSystem& operator=(const OutputSystem&) = delete;
        static OutputSystem& get_instance(std::ostream& out = std::cout);

        void set_stream(std::ostream& stream);
        void print_msg(const std::string_view msg, const std::string_view end = "\n");
        void print_msg(const std::initializer_list<std::string_view> parts,
                        const std::string_view sep = " ",
                        const std::string_view end = "\n");
    };

    inline OutputSystem& out = OutputSystem::get_instance();
}

#endif