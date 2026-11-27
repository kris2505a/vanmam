#pragma once
#include "core/core.h"
#include "core/types.h"
#include "core/events.h"
#include "core/input.h"

#include <functional>
#include <string>
#include <string_view>

// Forward-declare Windows types to avoid leaking <Windows.h> macros into headers
struct HWND__;
typedef HWND__* HWND;
using WPARAM = unsigned long long;
using LPARAM = long long;
using LRESULT = long long;
using UINT = unsigned int;

NS(pf)

using CallbackFn = std::function<void(ev::event&)>;

struct window_create_info {
    u32 width;
    u32 height;
    std::string title;
    CallbackFn callback;
};

class VANMAM_API window {
public:
    ~window();

    window(const window&) = delete;
    window& operator=(const window&) = delete;
    window(window&&) = delete;
    window& operator=(window&&) = delete;

    static result<window> create(const window_create_info& create_info);

    void pump_events();

    u32 get_width() const;
    u32 get_height() const;
    std::string_view get_title() const;
    HWND get_hwnd() const;

    static key_code to_key_code(WPARAM vk, LPARAM data);

private:
    window() = default;

private:
    bool setup_window_class();
    bool create_window();
    void show_window();

    static LRESULT __stdcall win_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);

private:
    window_create_info _create_info;
    HWND _hwnd = nullptr;
    std::wstring _class_name = L"vanmam";
};

END_NS