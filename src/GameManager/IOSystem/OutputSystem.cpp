#include "OutputSystem.h"

namespace Game{
    OutputSystem& OutputSystem::get_instance(std::ostream& out){
        static OutputSystem instance(out);
        return instance;
    }

    void OutputSystem::set_stream(std::ostream& stream){
        out = &stream;
    }

    void OutputSystem::print_msg(const std::string_view msg, const std::string_view end){
        if (out){
            *out << msg << end;
        }
    }

    void OutputSystem::print_msg(const std::initializer_list<std::string_view> parts, const std::string_view sep, const std::string_view end){
        if (!out) return;

        if (!parts.size()){
            *out << end;
            return;
        }

        const auto* data = parts.begin();
        *out << data[0];
        for (size_t i = 1; i < parts.size(); i++){
            *out << sep << data[i];
        }
        *out << end;
    }
}