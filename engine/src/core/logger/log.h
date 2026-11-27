#pragma once
#include "core/core.h"
#include "core/types.h"

#include <format>

NS_VANMAM

enum class log_type {
    info = 0,
    debug,
    warn,
    error,
    fatal
};



class VANMAM_API core_log {
public:
    template<typename... Args>
    static void format_and_log(std::string_view project_name, log_type type, std::string_view str, Args&&... args) {
        auto msg = std::vformat(str, std::make_format_args(args...));
        log_message(project_name, type, msg);
    }
private:
    static std::string to_string(log_type type);
    static void log_message(std::string_view project_name, log_type type, std::string_view message);
};

END_NS
