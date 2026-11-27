#include "image.h"


NS(rh)

image::image(std::nullptr_t) {}

auto image::null() -> image {
    return image(nullptr);
}

END_NS