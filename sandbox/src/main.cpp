#include "app.h"
#include "core/core.h"

int main() {
    app app_inst = nullptr;

    if (!app_inst.init()) {
        return -1;
    }

    while (app_inst.is_running()) {
        app_inst.poll_events();
    }

    app_inst.shut_down();

    return 0;
}