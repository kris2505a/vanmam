#pragma once
#include "core/core.h"
#include "core/types.h"
#include <d3d12.h>

NS(rh) 


class VANMAM_API device {
public:
    device(std::nullptr_t);
    ~device() = default;
    static auto create() -> result<device>;

    ID3D12Device* native_device() const;
    ID3D12CommandQueue* native_queue() const;

    device(device&) = delete;
    device& operator=(const device&) = delete;
    
    device(device&&) noexcept = default;
    device& operator=(device&&) noexcept = default;

private:
    device() = default;

private:
    com_ref<ID3D12Device> _device_handle;
    com_ref<ID3D12CommandQueue> _queue_handle;
};

END_NS
