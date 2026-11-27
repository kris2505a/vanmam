#pragma once
#include "logger/log.h"

#define VM_DBG(msg, ...) vm::core_log::format_and_log(PROJECT_NAME, vm::log_type::debug, msg, ##__VA_ARGS__)
#define VM_WRN(msg, ...) vm::core_log::format_and_log(PROJECT_NAME, vm::log_type::warn,  msg, ##__VA_ARGS__)
#define VM_INF(msg, ...) vm::core_log::format_and_log(PROJECT_NAME, vm::log_type::info,  msg, ##__VA_ARGS__)
#define VM_ERR(msg, ...) vm::core_log::format_and_log(PROJECT_NAME, vm::log_type::error, msg, ##__VA_ARGS__)
#define VM_FAT(msg, ...) vm::core_log::format_and_log(PROJECT_NAME, vm::log_type::fatal, msg, ##__VA_ARGS__)