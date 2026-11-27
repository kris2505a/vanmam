#include "device.h"
#include "core/logger.h"

NS(rh)

device::device(std::nullptr_t) {
    //NONE. NOTHING. NADA.
}

auto device::create() -> result<device> {

    device dev(nullptr);
    HRESULT hr = D3D12CreateDevice(
        nullptr,
        D3D_FEATURE_LEVEL_11_1,
        IID_PPV_ARGS(&dev._device_handle)
    );

    if (FAILED(hr)) {
        error err(hr, "Failed to create device");
        return failure(err);
    }

    D3D12_COMMAND_QUEUE_DESC qd {
        .Type = D3D12_COMMAND_LIST_TYPE_DIRECT,
        .Priority = D3D12_COMMAND_QUEUE_PRIORITY_NORMAL,
        .Flags = D3D12_COMMAND_QUEUE_FLAG_NONE,
        .NodeMask = 0
    };

    hr = dev._device_handle->CreateCommandQueue(&qd, IID_PPV_ARGS(&dev._queue_handle));

    if (FAILED(hr)) {
        error err(hr, "Failed to create command queue");
        return failure(err);
    }
    return std::move(dev);
}

ID3D12Device* device::native_device() const {
    return _device_handle.Get();
}

ID3D12CommandQueue* device::native_queue() const {
    return _queue_handle.Get();
}

END_NS