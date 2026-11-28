#include "app.h"
#include "core/core.h"

#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_win32.h>

VULKAN_HPP_DEFAULT_DISPATCH_LOADER_DYNAMIC_STORAGE

VKAPI_ATTR vk::Bool32 VKAPI_CALL debug_callback(
    vk::DebugUtilsMessageSeverityFlagBitsEXT in_message_severity,
    [[maybe_unused]] vk::DebugUtilsMessageTypeFlagsEXT in_message_type,
    const vk::DebugUtilsMessengerCallbackDataEXT* in_callback_data,
    [[maybe_unused]] void* in_user_data) {

    switch (in_message_severity) {
        case vk::DebugUtilsMessageSeverityFlagBitsEXT::eInfo:
            VM_INF("[VK Validation] : {}", in_callback_data->pMessage);
            break;

        case vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning:
            VM_WRN("[VK Validation] : {}", in_callback_data->pMessage);
            break;

        case vk::DebugUtilsMessageSeverityFlagBitsEXT::eError:
            VM_ERR("[VK Validation] : {}", in_callback_data->pMessage);
            break;

        case vk::DebugUtilsMessageSeverityFlagBitsEXT::eVerbose:
            VM_FAT("[VK Validation] : {}", in_callback_data->pMessage);
            break;
    }
    return vk::False;
}

vm::result<vk::Instance> create_instance() {
    vk::ApplicationInfo app_info{
        .pApplicationName = "vanmam",
        .applicationVersion = vk::makeVersion(1, 0, 0),
        .pEngineName = "engine",
        .engineVersion = vk::makeVersion(1, 0, 0),
        .apiVersion = vk::ApiVersion13
    };

    std::vector<const char*> extensions{
        vk::KHRSurfaceExtensionName,
        vk::KHRWin32SurfaceExtensionName
    };

    std::vector<const char*> layers;

#ifdef VM_DEBUG
    extensions.push_back(vk::EXTDebugUtilsExtensionName);
    layers.push_back("VK_LAYER_KHRONOS_validation");
#endif

    vk::InstanceCreateInfo create_info{
        .pApplicationInfo = &app_info,
        .enabledLayerCount = static_cast<vm::u32>(layers.size()),
        .ppEnabledLayerNames = layers.data(),
        .enabledExtensionCount = static_cast<vm::u32>(extensions.size()),
        .ppEnabledExtensionNames = extensions.data(),
    };

    auto [ins_res, instance] = vk::createInstance(create_info);

    if (ins_res != vk::Result::eSuccess) {
        vm::error er(vk::to_string(ins_res));
        return vm::result<vk::Instance>::err(std::move(er));
    }

    return vm::result<vk::Instance>::ok(std::move(instance));
}

vm::result<vk::DebugUtilsMessengerEXT> create_debug_messenger(vk::Instance& instance) {
    vk::DebugUtilsMessengerCreateInfoEXT create_info{
        .messageSeverity = vk::DebugUtilsMessageSeverityFlagBitsEXT::eInfo |
                           vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning |
                           vk::DebugUtilsMessageSeverityFlagBitsEXT::eError |
                           vk::DebugUtilsMessageSeverityFlagBitsEXT::eVerbose,
        .messageType = vk::DebugUtilsMessageTypeFlagBitsEXT::eGeneral |
                       vk::DebugUtilsMessageTypeFlagBitsEXT::ePerformance |
                       vk::DebugUtilsMessageTypeFlagBitsEXT::eValidation,
        .pfnUserCallback = debug_callback,
        .pUserData = nullptr
    };

    auto [res, messenger] = instance.createDebugUtilsMessengerEXT(create_info);

    if (res != vk::Result::eSuccess) {
        return vm::result<vk::DebugUtilsMessengerEXT>::err({ vk::to_string(res) });
    }

    return vm::result<vk::DebugUtilsMessengerEXT>::ok({ std::move(messenger) });
}

int main() {
    VULKAN_HPP_DEFAULT_DISPATCHER.init(vkGetInstanceProcAddr);
    app app_inst = nullptr;
    if (!app_inst.init()) {
        return -1;
    }

    auto ins_res = create_instance();
    if (!ins_res) {
        VM_FAT("Failed to create instance: {}", ins_res.get_error());
        return -1;
    }

    auto instance = ::std::move(*ins_res);
    VULKAN_HPP_DEFAULT_DISPATCHER.init(instance);


    auto dbg_res = create_debug_messenger(instance);
    if (!dbg_res) {
        VM_FAT("Failed to create dbg_messenger: {}", dbg_res.get_error());
        instance.destroy();
        return -1;
    }
    auto debug = std::move(*dbg_res);

    vk::Win32SurfaceCreateInfoKHR surface_info{
        .hinstance = GetModuleHandle(0),
        .hwnd = app_inst.get_window().get_hwnd(),
    };

    auto [surf_res, surface_khr] = instance.createWin32SurfaceKHR(surface_info);

    if (surf_res != vk::Result::eSuccess) {
        vm::error err(vk::to_string(surf_res));
        VM_FAT("Failed to create surface: {}", err);
        instance.destroy();
        app_inst.shut_down();
        return -1;
    }

    while (app_inst.is_running()) {
        app_inst.poll_events();
    }

    instance.destroySurfaceKHR(surface_khr);
    instance.destroy();
    app_inst.shut_down();
}
