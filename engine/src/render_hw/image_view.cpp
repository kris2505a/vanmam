#include "image_view.h"

NS(rh)

image_view::image_view(std::nullptr_t) {}


auto image_view::create(device& dev, image& img) -> result<image_view> {
    image_view view(nullptr);
    if (!image_view::_desc_heap) {
        D3D12_DESCRIPTOR_HEAP_DESC dhd {
            .Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV,
            .NumDescriptors = 2,
            .Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE,
            .NodeMask = 0
        };

        HRESULT hr = dev.native_device()->CreateDescriptorHeap(&dhd, IID_PPV_ARGS(&image_view::_desc_heap));
            
        if (FAILED(hr)) {
            return failure(error(hr, "failed to create descriptor heap"));
        }

        image_view::_desc_size = dev.native_device()->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
    }

    view._rtv_handle = image_view::_desc_heap->GetCPUDescriptorHandleForHeapStart();


    view._rtv_handle.ptr += image_view::_desc_size * image_view::_desc_slot;
    
    dev.native_device()->CreateRenderTargetView(
        img._image.Get(),
        nullptr,
        view._rtv_handle
    );

    image_view::_desc_slot++;

    return std::move(view);
}

END_NS