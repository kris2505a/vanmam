target("sandbox")
set_kind("binary")

add_files("src/**.cpp")
add_headerfiles("src/**.h")

add_includedirs("src")

add_deps("engine")

add_defines("PROJECT_NAME=\"sandbox\"")
add_defines("VULKAN_HPP_NO_EXCEPTIONS")
add_defines("VULKAN_HPP_NO_STRUCT_CONSTRUCTORS")
add_defines("VULKAN_HPP_DISPATCH_LOADER_DYNAMIC=1", "VK_USE_PLATFORM_WIN32_KHR", { public = true })

-- temporary

local vulkan_sdk = os.getenv("VULKAN_SDK")

if not vulkan_sdk then
  raise("VULKAN_SDK not found")
end

add_includedirs(path.join(vulkan_sdk, "Include"))
add_linkdirs(path.join(vulkan_sdk, "Lib"))

add_links("vulkan-1")

if is_plat("linux") then
  add_defines("PF_LINUX")
elseif is_plat("windows") then
  add_defines("PF_WINDOWS")
end
set_targetdir("$(projectdir)/bin/$(mode)")
set_objectdir("$(projectdir)/obj/$(mode)/$(name)")
