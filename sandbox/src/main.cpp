#include "platform/window.h"
#include "core/core.h"

void handle_event(vm::ev::event& e) {
    vm::ev::dispatcher dispatcher(e);
    dispatcher.dispatch<vm::ev::key_press>([](auto& ev) -> bool {
        VM_INF("Key Press: {} | Repeat: {}", static_cast<vm::u8>(ev.key), ev.repeat);
        return true;
    });
}

class app {
public:
    app(std::nullptr_t) {}
    bool init() {

        vm::pf::window::create_info info {
            .width = 1280,
            .height = 720,
            .title = "xxxxxxx",
            .callback = std::bind(&app::handle_event, this, std::placeholders::_1)
        };

        auto res = vm::pf::window::create(info);
        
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

    void poll_events() {
        m_window.pump_events();
    }

    void handle_event(vm::ev::event& e) {
        vm::ev::dispatcher dispatcher(e);
        dispatcher.dispatch<vm::ev::quit>([this](vm::ev::quit& e) {
            m_running = false;
            return true;
        });
    }

    void shut_down() {
    }

private:
    vm::pf::window m_window = nullptr;
    bool m_running = true;
};

int main() {

    app app_inst = nullptr;
    if (!app_inst.init()) {
        return -1;
    }

    while (app_inst.is_running()) {
        app_inst.poll_events();
    }

    app_inst.shut_down();
    
}