#pragma once
#include "core/core.h"
#include <functional>

namespace vm {

    struct create_info {
        u32 width;
        u32 height;
        std::string title;
        std::function<void(ev::event& ev)> callback;
    };

    namespace pf {
        class window {
        public:
            virtual ~window() = default;
            virtual void poll_events() = 0;
            
        protected:
            window(const create_info& info);

        protected:
            create_info m_info;
        };
    }

    class VANMAM_API window {
        friend class pf::window;
    public:
        window(std::nullptr_t);
        ~window();
        
        window(const window&) = delete;
        window& operator=(const window&) = delete;

        window(window&&) noexcept = default;
        window& operator=(window&&) noexcept = default;

    private:
        pf::window* m_window_handle;
    };

}
