#pragma once
#include "core/core.h"
#include <d3d12.h>
#include "core/types.h"
#include "device.h"
#include "image.h"

NS(rh)

class VANMAM_API image_view {
public:
    image_view(std::nullptr_t);
    ~image_view() = default;

    static auto create(device& dev, image& img) -> result<image_view>;

private:
    image_view() = default;

private:

    D3D12_CPU_DESCRIPTOR_HANDLE _rtv_handle;

    inline static com_ref<ID3D12DescriptorHeap> _desc_heap;
    inline static u32 _desc_size = 0;
    inline static u32 _desc_slot = 0;
};

END_NS