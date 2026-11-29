#pragma once
#include "platform/window.h"
#include "core/core.h"

class app {
public:
    app(std::nullptr_t) {}
    bool init() {

        vm::window_create_info info {
            .width = 1280,
            .height = 720, 
            .title = "xxxxxxx",
            .callback = std::bind(&app::handle_event, this, std::placeholders::_1)
        };

        auto res = vm::window::create(info);
        
        if (!res) {
            VM_FAT("Failed to create window!");
            return false;
        }

        m_window = std::move(*res);
        return true;
    }

    bool is_running() {
        return m_running;
    }

    // const vm::pf::window& get_window() const {
    //     return m_window;
    // }

    void poll_events() {
        m_window.poll_events();
    }

    void handle_event(vm::ev::event& e) {
        vm::ev::dispatcher dispatcher(e);
        dispatcher.dispatch<vm::ev::quit>([this](vm::ev::quit& e) {
            m_running = false;
            return true;
        });

        dispatcher.dispatch<vm::ev::key_press>([this](vm::ev::key_press& e) {
            VM_INF("Key Pressed: {} | Repeat: {}", static_cast<vm::u8>(e.key), e.repeat);
            return true;
        });
    }

    void shut_down() {
    }

private:
    vm::window m_window = nullptr;
    bool m_running = true;
};