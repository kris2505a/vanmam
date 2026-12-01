target("sandbox")
set_kind("binary")

add_files("src/**.cpp")
add_headerfiles("src/**.h")

add_includedirs("src")

add_deps("engine")

add_defines("PROJECT_NAME=\"sandbox\"")
add_defines("VULKAN_HPP_NO_EXCEPTIONS")
add_defines("VULKAN_HPP_NO_STRUCT_CONSTRUCTORS")
add_defines("VK_USE_PLATFORM_XLIB_KHR")

add_packages("vulkan")
add_syslinks("vulkan")

if is_plat("linux") then
  add_defines("PF_LINUX")
elseif is_plat("windows") then
  add_defines("PF_WINDOWS")
end
set_targetdir("$(projectdir)/bin/$(mode)")
set_objectdir("$(projectdir)/obj/$(mode)/$(name)")
