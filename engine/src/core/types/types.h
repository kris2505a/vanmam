#pragma once

#ifndef WIN32_LEAN_AND_MEAN
    #define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
    #define NOMINMAX
#endif

#include <Windows.h>
#include <comdef.h>
#include <cstdint>
#include <string>
#include <string_view>

namespace vm {

using u8  = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

using i8  = std::int8_t;
using i16 = std::int16_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

using f32 = float;
using f64 = double;

inline std::string to_narrow(std::wstring_view wstr) {
    if (wstr.empty()) {
        return "";
    }

    const i32 size = WideCharToMultiByte(
        CP_UTF8,
        WC_ERR_INVALID_CHARS,
        wstr.data(),
        static_cast<i32>(wstr.size()),
        nullptr,
        0,
        nullptr,
        nullptr);

    if (size == 0) {
        return "";
    }

    std::string out(size, '\0');

    WideCharToMultiByte(
        CP_UTF8,
        WC_ERR_INVALID_CHARS,
        wstr.data(),
        static_cast<i32>(wstr.size()),
        out.data(),
        size,
        nullptr,
        nullptr);

    return out;
}

inline std::wstring to_wide(std::string_view str) {
    if (str.empty()) {
        return L"";
    }

    const i32 size = MultiByteToWideChar(
        CP_UTF8,
        MB_ERR_INVALID_CHARS,
        str.data(),
        static_cast<i32>(str.size()),
        nullptr,
        0);

    if (size == 0) {
        return L"";
    }

    std::wstring out(size, L'\0');

    MultiByteToWideChar(
        CP_UTF8,
        MB_ERR_INVALID_CHARS,
        str.data(),
        static_cast<i32>(str.size()),
        out.data(),
        size);

    return out;
}

inline std::string error_message(HRESULT hr) {
    _com_error err(hr);
#ifdef _UNICODE
    return to_narrow(err.ErrorMessage());
#else
    return std::string(err.ErrorMessage());
#endif
}

}