#include "window.h"

namespace vm {

    window::window(std::nullptr_t) {

    }

    window::~window() {
        if (m_window_handle) {
            delete m_window_handle;
        }
    }


    namespace pf {
        window::window(const create_info& info) 
            : m_info(info) {}
    
    }


}