#pragma once
#include "core/core.h"
#include <functional>
#include <GLFW/glfw3.h>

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

    private:
        pf::window* m_window_handle;
    };

}
