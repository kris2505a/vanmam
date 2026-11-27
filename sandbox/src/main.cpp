#include "core/logger.h"
#include "platform/window.h"

#include "core/events.h"

#include "render_hw/device.h"
#include "render_hw/swap_chain.h"
#include "render_hw/image.h"
#include "render_hw/image_view.h"

bool running = true;

void handle_event(vm::ev::event& e) {
    vm::ev::dispatcher dp(e);

    dp.dispatch<vm::ev::quit>([](const vm::ev::quit& e) -> bool {
        running = false;
        VM_INF("exitting: {}", e.exit_code);
        return true;
    });

}

int main() {
    
    auto info = vm::pf::window_create_info {
        .width = 1280,
        .height = 720,
        .title = "vanmam",
        .callback = std::bind(handle_event, std::placeholders::_1)
    };

    auto win_res = vm::pf::window::create(info);

    if (!win_res) {

        VM_FAT("{}", win_res.error());
        return -1;
    }

    auto win = *win_res;

    auto [d_res, dev] = vm::rh::device::create();

    vm::rh::swap_chain::create_info sc_info {
        .width = 1280,
        .height = 720,
        .buffer_count = 2,
        .hwnd = window->get_hwnd(),
        .p_device = &dev
    };

    auto [s_res, swapch] = vm::rh::swap_chain::create(sc_info);

    if (s_res != vm::status::success) {
        VM_FAT("Failed to create swap_chain");
        return -1;
    }

    std::vector<vm::rh::image> buffers;
    std::vector<vm::rh::image_view> target_views;

    for (vm::u32 i = 0; i < 2; i++) {
        auto [buf_res, buf] = swapch.get_buffer(i);

        if (buf_res != vm::status::success) {
            VM_FAT("Failed to retrieve back buffer");
            return -1;
        }

        auto [vw_res, tv] = vm::rh::image_view::create(dev, buf);
        
        if (vw_res != vm::status::success) {
            VM_FAT("Failed to create image_view!");
            return -1;
        }
        
        buffers.push_back(std::move(buf));
        target_views.push_back(std::move(tv));
    }

    while (running) {
        window->pump_events();
        swapch.flip_buffers();
    }
}