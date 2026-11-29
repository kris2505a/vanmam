#pragma once

#include "core/api.h"
#include "core/types/types.h"


#include <format>
#include <source_location>
#include <string>

namespace vm {

class VANMAM_API error {
public:
    error(std::string_view error_msg, const std::source_location& location = std::source_location::current())
        : m_error(error_msg)
        , m_file(location.file_name())
        , m_func_called(location.function_name())
        , m_line(location.line())
    {
    }
#ifdef _WIN32
    error(HRESULT hr, std::string_view error_msg, const std::source_location& location = std::source_location::current())
        : m_file(location.file_name())
        , m_func_called(location.function_name())
        , m_line(location.line())
        , m_hr(hr)

    {
        _com_error err(hr);
        std::wstring msg = err.ErrorMessage();
        m_error = std::format("{} : {}", error_msg, to_narrow(msg));
    }
#endif

    ~error() = default;

#ifdef _WIN32
    HRESULT get_hr() const
    {
        return m_hr;
    }
#endif

    std::string_view get_error() const
    {
        return m_error;
    }

    std::string_view get_file() const
    {
        return m_file;
    }

    std::string_view get_func_name() const
    {
        return m_func_called;
    }

    u32 get_line() const
    {
        return m_line;
    }

private:
    std::string m_error;
    std::string m_file;
    std::string m_func_called;
    u32 m_line{ 0 };
#ifdef _WIN32
    HRESULT m_hr{ S_OK };
#endif
};

}

template<>
struct std::formatter<vm::error>
{
    constexpr auto parse(std::format_parse_context& ctx)
    {
        return ctx.begin();
    }

    auto format(const vm::error& err, std::format_context& ctx) const
    {
        return std::format_to(
            ctx.out(),
            "{} | {} ({}:{})",
            err.get_error(),
            err.get_func_name(),
            err.get_file(),
            err.get_line());
    }
};