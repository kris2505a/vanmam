#pragma once

#include "core/core.h"

#include <Windows.h>
#include <functional>
#include <string>

namespace vm::pf {

using callback_fn = std::function<void(ev::event&)>;

class VANMAM_API window {
public:

    struct create_info {
        u32 width;
        u32 height;
        std::string title;
        callback_fn callback;
    };

    window(std::nullptr_t) {};
    ~window();

    window(const window&) = delete;
    window& operator=(const window&) = delete;

    window(window&& other) noexcept;
    window& operator=(window&& other) noexcept;

    static result<window> create(const create_info& info);

    void pump_events();

    u32 get_width() const;
    u32 get_height() const;
    std::string_view get_title() const;
    HWND get_hwnd() const;

    static key_code to_key_code(WPARAM vk, LPARAM l_param);

private:
    explicit window(const create_info& info);
    void register_window_class();
    void create_native_window();
    void show_native_window();

    static LRESULT CALLBACK window_proc(HWND hwnd, UINT u_msg, WPARAM w_param, LPARAM l_param);

private:
    create_info m_create_info{};

    HWND m_hwnd{ nullptr };
    HINSTANCE m_h_instance{ nullptr };
    WNDCLASSEXW m_window_class{};
    std::wstring m_class_name{ L"vanmam" };
};

}