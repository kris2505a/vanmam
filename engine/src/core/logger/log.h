#pragma once

#include "core/api.h"

#include <format>
#include <string>
#include <string_view>

namespace vm {

#define VM_DBG(msg, ...) vm::core_log::format_and_log(PROJECT_NAME, vm::log_type::debug, msg, ##__VA_ARGS__)
#define VM_WRN(msg, ...) vm::core_log::format_and_log(PROJECT_NAME, vm::log_type::warn,  msg, ##__VA_ARGS__)
#define VM_INF(msg, ...) vm::core_log::format_and_log(PROJECT_NAME, vm::log_type::info,  msg, ##__VA_ARGS__)
#define VM_ERR(msg, ...) vm::core_log::format_and_log(PROJECT_NAME, vm::log_type::error, msg, ##__VA_ARGS__)
#define VM_FAT(msg, ...) vm::core_log::format_and_log(PROJECT_NAME, vm::log_type::fatal, msg, ##__VA_ARGS__)

enum class log_type {
    info = 0,
    debug,
    warn,
    error,
    fatal
};

class VANMAM_API core_log {
public:
    template<typename... args>
    static void format_and_log(std::string_view project_name, log_type type, std::string_view str, args&&... format_args)
    {
        auto msg = std::vformat(str, std::make_format_args(format_args...));
        log_message(project_name, type, msg);
    }

private:
    static std::string to_string(log_type type);
    static void log_message(std::string_view project_name, log_type type, std::string_view message);
};

}