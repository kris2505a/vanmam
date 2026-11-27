#pragma once

#include "core/core.h"
#include "core/types.h"
#include "device.h"
#include <dxgi1_6.h>
#include "image.h"

NS(rh)

class VANMAM_API swap_chain {
public:
    struct create_info {
        u32 width = 0;
        u32 height = 0;
        u32 buffer_count = 0;
        HWND hwnd = nullptr;
        device* p_device = nullptr;
    };

    swap_chain(std::nullptr_t);

    swap_chain(swap_chain&) = delete;
    swap_chain& operator=(const swap_chain&) = delete;

    swap_chain(swap_chain&&) noexcept = default;
    swap_chain& operator=(swap_chain&&) noexcept = delete;

public:
    static auto create(const create_info& info) -> result<swap_chain>;
    auto flip_buffers() -> void;
    auto get_buffer(u32 idx) -> result<image>;

private:
    swap_chain(const create_info& info) : _info(info) {}

private:
    com_ref<IDXGIFactory7> _factory_handle;
    com_ref<IDXGISwapChain4> _swap_chain_handle;
    create_info _info;
};

END_NS