#include "window.h"
#include <memory>

namespace vm {

    window::window(std::nullptr_t) : m_window_handle(nullptr) {}

    window::window(window&& other) noexcept {
        this->m_window_handle = other.m_window_handle;
        other.m_window_handle = nullptr;
    }

    window& window::operator=(window&& other) noexcept {
        if (this == &other) {
            return *this;
        }

        if (this->m_window_handle) {
            delete this->m_window_handle;
        }

        this->m_window_handle = other.m_window_handle;
        other.m_window_handle = nullptr;

        return *this;
    }

    result<window> window::create(const window_create_info& info) {
        auto res = pf::window::create(info);
        if (!res) {
            return result<window>::err(std::move(res.get_error()));
        }

        window win = nullptr;
        win.m_window_handle = std::move(*res);

        return result<window>::ok(std::move(win));
    }

    void window::poll_events() {
        if (!m_window_handle) {
            VM_ERR("vm::pf::window* m_window_handle is nullptr");
        }
        m_window_handle->poll_events();
    }

    window::~window() {
        if (m_window_handle) {
            delete m_window_handle;
        }
    }

    const pf::window& window::get_internal_window() const {
        return *m_window_handle;
    }


    namespace pf {

        u8 window::s_window_count = 0;

        window::window(const window_create_info& info) : m_info(info) {}

        result<window*> window::create(const window_create_info& info) {
            std::unique_ptr<window> win(new window(info));
            if (s_window_count == 0) {
                if (!glfwInit()) {
                    return result<window*>::err({ "Failed to init glfw" });
                }
                glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
                glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
            }

            win->m_window = glfwCreateWindow(info.width, info.height, info.title.c_str(), nullptr, nullptr);
            
            if (!win->m_window) {
                return result<window*>::err({ "Failed to create window" });
            }
            win->map_callback();
            glfwSetWindowUserPointer(win->m_window, win.get());
            s_window_count++;
            return result<window*>::ok(std::move(win.release()));
        }

        void window::map_callback() {
            glfwSetKeyCallback(m_window, [](GLFWwindow* native_win, int key, int scancode, int action, int mods) -> void {
                auto win = static_cast<window*>(glfwGetWindowUserPointer(native_win));
                if (!win) {
                    VM_ERR("Failed to retrieve vm::pf::window* handle from glfw!");
                    return;
                }
                auto conv_key = win->to_key_code(key);

                if (GLFW_PRESS == action) {
                    ev::key_press e(conv_key, false);
                    win->m_info.callback(e);
                }
                else if (GLFW_REPEAT == action) {
                    ev::key_press e(conv_key, true);
                    win->m_info.callback(e);
                }
                else {
                    ev::key_release e(conv_key);
                    win->m_info.callback(e);
                }

            });

            glfwSetCursorPosCallback(m_window, [](GLFWwindow* native_win, f64 xpos, f64 ypos) {
                auto win = static_cast<window*>(glfwGetWindowUserPointer(native_win));
                if (!win) {
                    VM_ERR("Failed to retrieve vm::pf::window* handle from glfw!");
                    return;
                }

                ev::mouse_move e(static_cast<f32>(xpos), static_cast<f32>(ypos));
                win->m_info.callback(e);
            });


            glfwSetMouseButtonCallback(m_window, [](GLFWwindow* native_win, int button, int action, int mods) {
                auto win = static_cast<window*>(glfwGetWindowUserPointer(native_win));
                if (!win) {
                    VM_ERR("Failed to retrieve vm::pf::window* handle from glfw!");
                    return;
                }

                button_code btn;
                if (GLFW_MOUSE_BUTTON_LEFT == button) {
                    btn = button_code::left_mouse;
                }
                else if(GLFW_MOUSE_BUTTON_RIGHT == button) {
                    btn = button_code::right_mouse;
                }
                else if (GLFW_MOUSE_BUTTON_MIDDLE == button) {
                    btn = button_code::middle_mouse;
                }
                //TODO: Handle additional buttons

                if (GLFW_PRESS == action) {
                    ev::button_press e(btn);
                    win->m_info.callback(e);
                }
                else if(GLFW_RELEASE == action) {
                    ev::button_release e(btn);
                    win->m_info.callback(e);
                }
            });

            glfwSetScrollCallback(m_window, [](GLFWwindow* native_win, f64 xoffset, f64 yoffset) {
                auto win = static_cast<window*>(glfwGetWindowUserPointer(native_win));
                if (!win) {
                    VM_ERR("Failed to retrieve vm::pf::window* handle from glfw!");
                    return;
                }

                ev::mouse_scroll e(static_cast<f32>(xoffset), static_cast<f32>(yoffset));
                win->m_info.callback(e);
            });

            glfwSetFramebufferSizeCallback(m_window, [](GLFWwindow* native_win, i32 width, i32 height) {
                auto win = static_cast<window*>(glfwGetWindowUserPointer(native_win));
                if (!win) {
                    VM_ERR("Failed to retrieve vm::pf::window* handle from glfw!");
                    return;
                }

                ev::resize e(static_cast<u32>(width), static_cast<u32>(height));
                win->m_info.callback(e);
            });

            glfwSetWindowCloseCallback(m_window, [](GLFWwindow* native_win) {
                auto win = static_cast<window*>(glfwGetWindowUserPointer(native_win));
                if (!win) {
                    VM_ERR("Failed to retrieve vm::pf::window* handle from glfw!");
                    return;
                }

                ev::quit e;
                win->m_info.callback(e);
            });
        }

        window::~window() {
            if (m_window) {
                glfwDestroyWindow(m_window);
                s_window_count--;
            }

            if (s_window_count == 0) {
                glfwTerminate();
            }
        }


        void window::poll_events() {
            glfwPollEvents();
        }

        key_code window::to_key_code(i32 key) {
            if (key >= GLFW_KEY_A && key <= GLFW_KEY_Z) {
                return static_cast<key_code>(
                    static_cast<u8>(key_code::a) + (key - GLFW_KEY_A)
                );
            }
            else if (key >= GLFW_KEY_0 && key <= GLFW_KEY_9) {
                return static_cast<key_code>(
                    static_cast<u8>(key_code::n0) + (key - GLFW_KEY_0)
                );
            }
            else if (key >= GLFW_KEY_KP_0 && key <= GLFW_KEY_KP_9) {
                return static_cast<key_code>(
                    static_cast<u8>(key_code::np0) + (key - GLFW_KEY_KP_0)
                );
            }

            switch (key) {
                case GLFW_KEY_LEFT_CONTROL:  return key_code::ctrl;
                case GLFW_KEY_RIGHT_CONTROL: return key_code::r_ctrl;

                case GLFW_KEY_LEFT_ALT:      return key_code::alt;
                case GLFW_KEY_RIGHT_ALT:     return key_code::r_alt;

                case GLFW_KEY_LEFT_SHIFT:    return key_code::shift;
                case GLFW_KEY_RIGHT_SHIFT:   return key_code::r_shift;

                case GLFW_KEY_CAPS_LOCK:     return key_code::caps;
                case GLFW_KEY_TAB:           return key_code::tab;
                case GLFW_KEY_SPACE:         return key_code::space;

                case GLFW_KEY_SLASH:         return key_code::f_slash;
                case GLFW_KEY_BACKSLASH:     return key_code::b_slash;
                case GLFW_KEY_COMMA:         return key_code::comma;
                case GLFW_KEY_PERIOD:        return key_code::fullstop;
                case GLFW_KEY_MINUS:         return key_code::hyphen;
                case GLFW_KEY_EQUAL:         return key_code::equal;
                case GLFW_KEY_APOSTROPHE:    return key_code::apostrophe;
                case GLFW_KEY_LEFT_BRACKET:  return key_code::open_bracket;
                case GLFW_KEY_RIGHT_BRACKET: return key_code::close_bracket;

                case GLFW_KEY_HOME:          return key_code::home;
                case GLFW_KEY_INSERT:        return key_code::ins;
                case GLFW_KEY_DELETE:        return key_code::del;
                case GLFW_KEY_END:           return key_code::end;
                case GLFW_KEY_PAGE_UP:       return key_code::pg_up;
                case GLFW_KEY_PAGE_DOWN:     return key_code::pg_dn;

                case GLFW_KEY_UP:            return key_code::up;
                case GLFW_KEY_DOWN:          return key_code::down;
                case GLFW_KEY_LEFT:          return key_code::left;
                case GLFW_KEY_RIGHT:         return key_code::right;

                case GLFW_KEY_ENTER:         return key_code::enter;

                default:                     return key_code::none;
            }
        }

        GLFWwindow* window::get_native_window() const {
            return m_window;
        }
    
    }


}