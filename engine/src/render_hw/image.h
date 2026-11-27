#pragma once
#include "core/core.h"
#include "core/types.h"
#include <d3d12.h>

NS(rh)

class VANMAM_API image {

    friend class swap_chain;
    friend class image_view;
public:
    image(std::nullptr_t);
    ~image() = default;
    static auto null() -> image;
    image(image&) = delete;
    image& operator=(const image&) = delete;

    image(image&&) = default;
    image& operator=(image&&) = default;

private:
    image() = default;

private:
    com_ref<ID3D12Resource> _image;
};

END_NS