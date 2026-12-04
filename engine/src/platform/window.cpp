#include "window.h"
#include "core/logger/log.h"

#include <cassert>
#include <utility>
#include <windowsx.h>

namespace vm::pf {

result<window> window::create(const create_info& info) {
    window win(info);

    win.register_window_class();
    win.create_native_window();

    if (!win.get_hwnd()) {
        return result<window>::err(error("Failed to create Win32 window"));
    }

    win.show_native_window();

    return result<window>::ok(::std::move(win));
}

window::window(const create_info& info)
    : m_create_info(info)
    , m_h_instance(GetModuleHandleW(nullptr)) {
}

window::window(window&& other) noexcept
    : m_create_info(std::move(other.m_create_info))
    , m_hwnd(other.m_hwnd)
    , m_h_instance(other.m_h_instance)
    , m_window_class(other.m_window_class)
    , m_class_name(std::move(other.m_class_name)) {
    other.m_hwnd = nullptr;
    other.m_h_instance = nullptr;

    if (m_hwnd) {
        SetWindowLongPtrW(m_hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));
    }
}

window& window::operator=(window&& other) noexcept {
    if (this != &other) {
        if (m_hwnd) {
            DestroyWindow(m_hwnd);
        }

        if (m_h_instance) {
            UnregisterClassW(m_class_name.c_str(), m_h_instance);
        }

        m_create_info = std::move(other.m_create_info);
        m_hwnd = other.m_hwnd;
        m_h_instance = other.m_h_instance;
        m_window_class = other.m_window_class;
        m_class_name = std::move(other.m_class_name);

        other.m_hwnd = nullptr;
        other.m_h_instance = nullptr;

        if (m_hwnd) {
            SetWindowLongPtrW(m_hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));
        }
    }

    return *this;
}

window::~window() {
    if (m_hwnd) {
        DestroyWindow(m_hwnd);
        m_hwnd = nullptr;
    }

    if (m_h_instance) {
        UnregisterClassW(m_class_name.c_str(), m_h_instance);
    }
}

u32 window::get_width() const {
    return m_create_info.width;
}

u32 window::get_height() const {
    return m_create_info.height;
}

std::string_view window::get_title() const {
    return m_create_info.title;
}

HWND window::get_hwnd() const {
    return m_hwnd;
}

void window::pump_events() {
    MSG msg{};
    while (PeekMessageW(&msg, m_hwnd, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}

LRESULT CALLBACK window::window_proc(HWND hwnd, UINT u_msg, WPARAM w_param, LPARAM l_param) {
    window* p_this = nullptr;

    if (u_msg == WM_NCCREATE) {
        auto* p_create = reinterpret_cast<CREATESTRUCTW*>(l_param);
        p_this = static_cast<window*>(p_create->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(p_this));
    }
    else {
        p_this = reinterpret_cast<window*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    }

    if (!p_this && u_msg != WM_GETMINMAXINFO) {
        VM_ERR("Win32 window pointer is null in window_proc");
        assert(false && "Win32 window pointer must not be null");
        std::abort();
    }

    if (p_this) {
        auto& callback = p_this->m_create_info.callback;

        switch (u_msg) {
        case WM_CLOSE:
        case WM_DESTROY: {
            ev::quit e{};
            callback(e);
            PostQuitMessage(0);
            return 0;
        }

        case WM_SYSKEYDOWN:
        case WM_KEYDOWN: {
            bool repeat = (l_param & 0x40000000) != 0;
            ev::key_press e(to_key_code(w_param, l_param), repeat);
            callback(e);
            return 0;
        }

        case WM_SYSKEYUP:
        case WM_KEYUP: {
            ev::key_release e(to_key_code(w_param, l_param));
            callback(e);
            return 0;
        }

        case WM_LBUTTONDOWN: {
            ev::button_press e(button_code::left_mouse);
            callback(e);
            return 0;
        }

        case WM_RBUTTONDOWN: {
            ev::button_press e(button_code::right_mouse);
            callback(e);
            return 0;
        }

        case WM_MBUTTONDOWN: {
            ev::button_press e(button_code::middle_mouse);
            callback(e);
            return 0;
        }

        case WM_LBUTTONUP: {
            ev::button_release e(button_code::left_mouse);
            callback(e);
            return 0;
        }

        case WM_RBUTTONUP: {
            ev::button_release e(button_code::right_mouse);
            callback(e);
            return 0;
        }

        case WM_MBUTTONUP: {
            ev::button_release e(button_code::middle_mouse);
            callback(e);
            return 0;
        }

        case WM_MOUSEMOVE: {
            i32 x = GET_X_LPARAM(l_param);
            i32 y = GET_Y_LPARAM(l_param);
            ev::mouse_move e(static_cast<f32>(x), static_cast<f32>(y));
            callback(e);
            return 0;
        }

        case WM_MOUSEWHEEL: {
            const i16 delta = GET_WHEEL_DELTA_WPARAM(w_param);
            ev::mouse_scroll e(0.0f, static_cast<f32>(delta) / WHEEL_DELTA);
            callback(e);
            return 0;
        }

        case WM_MOUSEHWHEEL: {
            const i16 delta = GET_WHEEL_DELTA_WPARAM(w_param);
            ev::mouse_scroll e(static_cast<f32>(delta) / WHEEL_DELTA, 0.0f);
            callback(e);
            return 0;
        }
        }
    }

    return DefWindowProcW(hwnd, u_msg, w_param, l_param);
}

void window::register_window_class() {
    m_window_class = WNDCLASSEXW{
        .cbSize = sizeof(WNDCLASSEXW),
        .lpfnWndProc = window::window_proc,
        .hInstance = m_h_instance,
        .hCursor = LoadCursorW(nullptr, IDC_ARROW),
        .lpszClassName = m_class_name.c_str(),
    };

    RegisterClassExW(&m_window_class);
}

void window::create_native_window() {
    std::wstring title = to_wide(get_title());

    m_hwnd = CreateWindowExW(
        0,
        m_class_name.c_str(),
        title.c_str(),
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        static_cast<int>(m_create_info.width),
        static_cast<int>(m_create_info.height),
        nullptr,
        nullptr,
        m_h_instance,
        this);
}

void window::show_native_window() {
    ShowWindow(m_hwnd, SW_SHOW);
}

key_code window::to_key_code(WPARAM vk, LPARAM l_param) {
    const u32 scan_code = (l_param >> 16) & 0xFF;
    const bool extended = (l_param & (1LL << 24)) != 0;

    if (vk == VK_SHIFT) {
        vk = MapVirtualKeyW(scan_code, MAPVK_VSC_TO_VK_EX);
    }
    else if (vk == VK_CONTROL) {
        vk = extended ? VK_RCONTROL : VK_LCONTROL;
    }
    else if (vk == VK_MENU) {
        vk = extended ? VK_RMENU : VK_LMENU;
    }

    if (vk >= 'A' && vk <= 'Z') {
        return static_cast<key_code>(static_cast<u8>(key_code::a) + (vk - 'A'));
    }
    else if (vk >= '0' && vk <= '9') {
        return static_cast<key_code>(static_cast<u8>(key_code::n0) + (vk - '0'));
    }
    else if (vk >= VK_NUMPAD0 && vk <= VK_NUMPAD9) {
        return static_cast<key_code>(static_cast<u8>(key_code::np0) + (vk - VK_NUMPAD0));
    }

    switch (vk) {
    case VK_LCONTROL:   return key_code::ctrl;
    case VK_RCONTROL:   return key_code::r_ctrl;
    case VK_LMENU:      return key_code::alt;
    case VK_RMENU:      return key_code::r_alt;
    case VK_LSHIFT:     return key_code::shift;
    case VK_RSHIFT:     return key_code::r_shift;
    case VK_CAPITAL:    return key_code::caps;
    case VK_TAB:        return key_code::tab;
    case VK_SPACE:      return key_code::space;
    case VK_OEM_2:      return key_code::f_slash;
    case VK_OEM_5:      return key_code::b_slash;
    case VK_OEM_COMMA:  return key_code::comma;
    case VK_OEM_PERIOD: return key_code::fullstop;
    case VK_OEM_MINUS:  return key_code::hyphen;
    case VK_OEM_PLUS:   return key_code::equal;
    case VK_OEM_7:      return key_code::apostrophe;
    case VK_OEM_4:      return key_code::open_bracket;
    case VK_OEM_6:      return key_code::close_bracket;
    case VK_HOME:       return key_code::home;
    case VK_INSERT:     return key_code::ins;
    case VK_DELETE:     return key_code::del;
    case VK_END:        return key_code::end;
    case VK_PRIOR:      return key_code::pg_up;
    case VK_NEXT:       return key_code::pg_dn;
    case VK_UP:         return key_code::up;
    case VK_DOWN:       return key_code::down;
    case VK_LEFT:       return key_code::left;
    case VK_RIGHT:      return key_code::right;
    case VK_RETURN:     return key_code::enter;
    default:            return key_code::none;
    }
}

}