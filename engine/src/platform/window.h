#pragma once
#include "core/core.h"
#include <functional>
#include <GLFW/glfw3.h>

#if defined(PF_LINUX)
#define GLFW_EXPOSE_NATIVE_X11
#include <GLFW/glfw3native.h>

#endif

namespace vm {

    struct window_create_info {
        u32 width;
        u32 height;
        std::string title;
        std::function<void(ev::event& ev)> callback;
    };

    namespace pf {
        class window {
        public:
            ~window();
            void poll_events();
            static result<window*> create(const window_create_info& info);
            GLFWwindow* get_native_window() const;

        private:
            key_code to_key_code(i32 key);
            void map_callback();
            window(const window_create_info& info);
        
        private:
            window_create_info m_info;
            GLFWwindow* m_window = nullptr;
            static u8 s_window_count;
        };
    }



    class VANMAM_API window {
        friend class pf::window;
    public:
        static result<window> create(const window_create_info& info);
        window(std::nullptr_t);
        ~window();
        
        window(const window&) = delete;
        window& operator=(const window&) = delete;

        window(window&&) noexcept;
        window& operator=(window&&) noexcept;

        void poll_events();
        const pf::window& get_internal_window() const;

    private:
        pf::window* m_window_handle;
    };


#if defined(PF_LINUX)

    struct x11_internals {
        Display* p_display;
        Window window;
    };

    inline result<x11_internals> get_internals(const window& win) {
        auto glfw_window = win.get_internal_window().get_native_window();
        if (!glfw_window) {
            return result<x11_internals>::err({ "GLFWwindow* passed is nullptr!" });
        }

        x11_internals ints;
        ints.p_display = glfwGetX11Display();
        ints.window = glfwGetX11Window(glfw_window);

        return result<x11_internals>::ok(std::move(ints));
    }

#endif

}
