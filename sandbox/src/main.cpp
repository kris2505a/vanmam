#include "app.h"
#include "core/core.h"

#include <vulkan/vulkan_raii.hpp>

#ifdef PF_LINUX
#define VK_USE_PLATFORM_XLIB_KHR
#include <vulkan/vulkan_xlib.h>
#include <X11/Xlib.h>
#endif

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

vm::result<vk::raii::Instance> create_instance(vk::raii::Context& context) {
    vk::ApplicationInfo app_info{
        .pApplicationName = "vanmam",
        .applicationVersion = vk::makeVersion(1, 0, 0),
        .pEngineName = "engine",
        .engineVersion = vk::makeVersion(1, 0, 0),
        .apiVersion = vk::ApiVersion13
    };

    std::vector<const char*> extensions{
        vk::KHRSurfaceExtensionName,
        VK_KHR_XLIB_SURFACE_EXTENSION_NAME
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

    auto [ins_res, instance] = context.createInstance(create_info);

    if (ins_res != vk::Result::eSuccess) {
        return vm::err(vk::to_string(ins_res));
    }

    return ::std::move(instance);
}

vm::result<vk::raii::DebugUtilsMessengerEXT> create_debug_messenger(vk::raii::Instance& instance) {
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
        return vm::err(vk::to_string(res));
    }

    return ::std::move(messenger);
}

vm::result<vk::raii::PhysicalDevice> pick_physical_device(vk::raii::Instance& instance) {
    auto [res, devices] = instance.enumeratePhysicalDevices();
    if (res != vk::Result::eSuccess) {
        auto msg = vk::to_string(res);
        return vm::err(msg);
    }

    auto iter = std::ranges::find_if(devices, [](const vk::PhysicalDevice& device) {
        auto deviceProps = device.getProperties();
        auto deviceFeatures = device.getFeatures();

        return deviceProps.deviceType == vk::PhysicalDeviceType::eDiscreteGpu && deviceFeatures.geometryShader;
    });

    if (iter == devices.end()) {
        return vm::err("Failed to find supported physical devices!");
    }
    return ::std::move(*iter);
}

::std::optional<vm::u32> get_graphics_index(vk::raii::PhysicalDevice& pd) {
    auto queue_family_properties = pd.getQueueFamilyProperties();

    auto qf_property = ::std::ranges::find_if(queue_family_properties, [](auto const& qfp) {
        return (qfp.queueFlags & vk::QueueFlagBits::eGraphics) != static_cast<vk::QueueFlags>(0);
    });
    
    if (qf_property == queue_family_properties.end()) {
        return ::std::nullopt;
    }

    auto gfx_index = static_cast<vm::u32>(std::distance(queue_family_properties.begin(), qf_property));
    return gfx_index;
}

vm::result<vk::raii::Device> create_device(vk::raii::PhysicalDevice& pd, vm::u32 gfx_index) {
    
    vm::f32 queue_priority = 0.5f;
    
    vk::DeviceQueueCreateInfo queue_info {
        .queueFamilyIndex = gfx_index,
        .queueCount = 1,
        .pQueuePriorities = &queue_priority
    };

    vk::StructureChain<vk::PhysicalDeviceFeatures2,
                   vk::PhysicalDeviceVulkan11Features,
                   vk::PhysicalDeviceVulkan13Features,
                   vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>
    featureChain = {
        {},                                    // vk::PhysicalDeviceFeatures2 (empty for now)
        {.shaderDrawParameters = true},        // Enable shader draw parameters from Vulkan 1.1
        {.dynamicRendering = true},            // Enable dynamic rendering from Vulkan 1.3
        {.extendedDynamicState = true}         // Enable extended dynamic state from the extension
    };

    std::vector<const char*> required_device_extn = {
        vk::KHRSwapchainExtensionName
    };


    vk::DeviceCreateInfo device_info {
        .pNext = &featureChain.get<vk::PhysicalDeviceFeatures2>(),
        .queueCreateInfoCount = 1,
        .pQueueCreateInfos = &queue_info,
        .enabledExtensionCount = static_cast<vm::u32>(required_device_extn.size()),
        .ppEnabledExtensionNames = required_device_extn.data()
    };

    auto [res, device] = pd.createDevice(device_info);
    
    if (res != vk::Result::eSuccess) {
        return vm::err(vk::to_string(res));
    }
    return std::move(device);
}

int main() {
    app app_inst = nullptr;
    if (!app_inst.init()) {
        return -1;
    }

    vk::raii::Context context;

    auto ins_res = create_instance(context);
    if (!ins_res) {
        VM_FAT("Failed to create instance: {}", ins_res.error());
        return -1;
    }

    auto instance = ::std::move(*ins_res);
    auto dbg_res = create_debug_messenger(instance);
    if (!dbg_res) {
        VM_FAT("Failed to create dbg_messenger: {}", dbg_res.error());
        return -1;
    }
    auto debug = std::move(*dbg_res);

    auto pd_res = pick_physical_device(instance);
    if (!pd_res) {
        VM_FAT("Failed to pick physical device: {}", pd_res.error());
        app_inst.shut_down();
        return -1;
    }

    auto gpu = std::move(*pd_res);
    
    auto gfx_index = get_graphics_index(gpu);
    
    if (!gfx_index.has_value()) {
        VM_FAT("GFX queues not supported!");
        return -1;
    }
    auto dev_res = create_device(gpu, gfx_index.value());

    if (!dev_res) {
        VM_FAT("Failed to create logical device: {}", dev_res.error());
        app_inst.shut_down();
        return -1;
    }

    auto device = std::move(*dev_res);
    vk::raii::Queue queue = device.getQueue(gfx_index.value(), 0);
    
    const auto props = gpu.getProperties();
    VM_INF("GPU: {}", props.deviceName.data());
    VM_INF("Driver: {}", props.driverVersion);

    auto intr = vm::get_internals(app_inst.get_window());

    if (!intr) {
        VM_FAT("couldn't recover window internals");
    }
    
    VkXlibSurfaceCreateInfoKHR surface_info {
        .sType = VK_STRUCTURE_TYPE_XLIB_SURFACE_CREATE_INFO_KHR,
        .pNext = nullptr,
        .flags = 0,
        .dpy = intr->p_display,
        .window = intr->window
    };

    VkSurfaceKHR raw_surface = VK_NULL_HANDLE;

    VkResult sur_res = vkCreateXlibSurfaceKHR(
        static_cast<VkInstance>(*instance),
        &surface_info,
        nullptr,
        &raw_surface
    );

    if (sur_res != VK_SUCCESS) {
        VM_FAT("Failed to create surface: {}", static_cast<int>(sur_res));
    }

    vk::raii::SurfaceKHR surface {
        instance,
        vk::SurfaceKHR{ raw_surface }
    }; 

    while (app_inst.is_running()) {
        app_inst.poll_events();
    }

    app_inst.shut_down();
}
