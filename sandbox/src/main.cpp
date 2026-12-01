#include "app.h"
#include "core/core.h"

#include <vulkan/vulkan_raii.hpp>

#ifdef PF_LINUX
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

::std::optional<vm::u32> get_present_index(const vk::raii::PhysicalDevice& pd, const vk::raii::SurfaceKHR& surface) {
    auto queue_family_properties = pd.getQueueFamilyProperties();

    for (vm::u32 i{ 0 }; i < queue_family_properties.size(); i++) {
        auto [res, val] = pd.getSurfaceSupportKHR(i, *surface);
        if (res == vk::Result::eSuccess) {
            return i;
        }
    }
    return std::nullopt;
}

vm::result<vk::raii::Device> create_device(vk::raii::PhysicalDevice& pd, vm::u32 gfx_index, const std::vector<const char*>& required_device_extn) {
    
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

vm::result<vk::raii::SurfaceKHR> create_surface(const vm::window& wnd, vk::raii::Instance& instance) {
    auto intr = vm::get_internals(wnd);

    if (!intr) {
        return vm::err("Failed to retrieve windows internals");
    }
    
    vk::XlibSurfaceCreateInfoKHR surface_info {
        .dpy = intr->p_display,
        .window = intr->window
    };

    auto [sur_res, surface] = instance.createXlibSurfaceKHR(surface_info);

    if (sur_res != vk::Result::eSuccess) {
        return vm::err(vk::to_string(sur_res));
    }
    return std::move(surface);
}

vm::result<vk::raii::SwapchainKHR> create_swapchain(vk::raii::PhysicalDevice& pd, vk::raii::Device& dev, vk::raii::SurfaceKHR& surface, vm::u32 gfx_index, vm::u32 present_index) {
    auto [cap_res, capabilities] = pd.getSurfaceCapabilitiesKHR(surface);
    if (cap_res != vk::Result::eSuccess) {
        return vm::err(vk::to_string(cap_res));
    }

    auto [f_res, formats] = pd.getSurfaceFormatsKHR(surface);
    if (f_res != vk::Result::eSuccess) {
        return vm::err(vk::to_string(f_res));
    }

    auto fmt_iter = std::ranges::find_if(formats, [](const vk::SurfaceFormatKHR& fmt) -> bool {
        return (fmt.format == vk::Format::eB8G8R8A8Srgb) && (fmt.colorSpace == vk::ColorSpaceKHR::eSrgbNonlinear);
    });
    
    if (fmt_iter == formats.end()) {
        return vm::err("vk::SurfaceFormatKHR not supported not supported!");
    }

    auto fmt = *fmt_iter;

    auto [p_res, modes] = pd.getSurfacePresentModesKHR(surface);
    if (p_res != vk::Result::eSuccess) {
        return vm::err(vk::to_string(p_res));
    }

    auto md_iter = std::ranges::find_if(modes, [](const vk::PresentModeKHR& md) -> bool {
        return md == vk::PresentModeKHR::eMailbox;
    });

    auto mode = (md_iter != modes.end()) ? *md_iter : vk::PresentModeKHR::eFifo;

    vk::Extent2D ext;
    if (capabilities.currentExtent.width != std::numeric_limits<vm::u32>::max()) {
        ext = capabilities.currentExtent;
    } 
    else {
        ext = vk::Extent2D {
            .width = 1280u,
            .height = 720u
        };

        ext.width = std::clamp(ext.width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
        ext.height = std::clamp(ext.height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height);


    }

    vm::u32 img_count = capabilities.maxImageCount + 1;
    if (capabilities.maxImageCount > 0 && img_count > capabilities.maxImageCount) {
        img_count = capabilities.maxImageCount;
    }

    vk::SwapchainCreateInfoKHR swap_chain_info {
        .surface = *surface,
        .imageFormat = fmt.format,
        .imageColorSpace = fmt.colorSpace,
        .imageExtent = ext,
        .imageArrayLayers = 1,
        .imageUsage = vk::ImageUsageFlagBits::eColorAttachment
    };

    std::array<vm::u32, 2> indices {
        gfx_index,
        present_index
    };

    if (gfx_index != present_index) {
        swap_chain_info.imageSharingMode = vk::SharingMode::eConcurrent;
        swap_chain_info.queueFamilyIndexCount = 2;
        swap_chain_info.pQueueFamilyIndices = indices.data();
    }

    else {
        swap_chain_info.imageSharingMode = vk::SharingMode::eExclusive;
        swap_chain_info.queueFamilyIndexCount = 0;
        swap_chain_info.pQueueFamilyIndices = nullptr;
    }

    swap_chain_info.compositeAlpha = vk::CompositeAlphaFlagBitsKHR::eOpaque;
    swap_chain_info.presentMode = mode;
    swap_chain_info.clipped = vk::True;
    swap_chain_info.oldSwapchain = nullptr;
    swap_chain_info.minImageCount = img_count;

    auto [sc_res, swapchain] = dev.createSwapchainKHR(swap_chain_info);
    if (sc_res != vk::Result::eSuccess) {
        return vm::err(vk::to_string(sc_res));
    }

    return std::move(swapchain);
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


    std::vector<const char*> required_device_extn = {
        vk::KHRSwapchainExtensionName
    };
    auto dev_res = create_device(gpu, gfx_index.value(), required_device_extn);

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


    auto sur_res = create_surface(app_inst.get_window(), instance);

    if (!sur_res) {
        VM_FAT("Failed to create surface: {}", sur_res.error());
        return -1;
    }

    auto surface = std::move(*sur_res);
    auto present_index = get_present_index(gpu, surface);

    
    if (!present_index) {
        VM_FAT("Present queues not supported!");
        return -1;
    }
    vk::raii::Queue pr_queue = device.getQueue(present_index.value(), 0);

    auto sc_res = create_swapchain(gpu, device, surface, gfx_index.value(), present_index.value());

    if (!sc_res) {
        VM_FAT("Failed to create swapchain: {}", sc_res.error());
        return -1;
    }

    auto swapchain = std::move(*sc_res);
    
    while (app_inst.is_running()) {
        app_inst.poll_events();
    }

    app_inst.shut_down();
}
