#include "swap_chain.h"
#include "core/logger.h"

NS(rh)

swap_chain::swap_chain(std::nullptr_t) {}

auto swap_chain::create(const create_info& info) -> result<swap_chain> {

    if (!info.p_device) {
        return failure(error("device is nullptr"));
    }

    swap_chain sc(nullptr);
    sc._info = info;

    HRESULT hr = CreateDXGIFactory2(0, IID_PPV_ARGS(&sc._factory_handle));

    if (FAILED(hr)) {
        return failure(error(hr, "failed to create factory"));
    }

    DXGI_SWAP_CHAIN_DESC1 sd = {
        .Width = info.width,
        .Height = info.height,
        .Format = DXGI_FORMAT_R8G8B8A8_UNORM,
        .SampleDesc = {
            .Count = 1,
            .Quality = 0
        },
        .BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT,
        .BufferCount = info.buffer_count,
        .Scaling = DXGI_SCALING_NONE,
        .SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD,
        .AlphaMode = DXGI_ALPHA_MODE_UNSPECIFIED,
        .Flags = 0
    };



    com_ref<IDXGISwapChain1> sc1;

    hr = sc._factory_handle->CreateSwapChainForHwnd(
        info.p_device->native_queue(),
        info.hwnd,
        &sd,
        nullptr,
        nullptr,
        &sc1
    );

    if (FAILED(hr)) {
        return failure(error(hr, "Failed to create swapchain 1"));
    }

    hr = sc1.As(&sc._swap_chain_handle);

	if (FAILED(hr)) {
		return failure(error(hr, "Failed to get swapchain4 from swapchain1"));
	}
    
    return std::move(sc);
}

auto swap_chain::get_buffer(u32 idx) -> result<image> {
    if (idx >= _info.buffer_count) {
        return failure(error("buffer index out of bounds!"));
    }

    auto img = image::null();
    HRESULT hr = _swap_chain_handle->GetBuffer(idx, IID_PPV_ARGS(&img._image));

    if (FAILED(hr)) {
        return failure(error(hr, "failed to get back buffer"));
    }
    
    return std::move(img);
}

auto swap_chain::flip_buffers() -> void {
    _swap_chain_handle->Present(1, 0);
}

END_NS