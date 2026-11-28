includes("src/core")
includes("src/platform")

target("engine")
set_kind("shared")


add_includedirs("src", { public = true })

-- Defines
add_defines("VM_SHARED_BUILD", "PROJECT_NAME=\"vanmam\"")

add_defines("UNICODE", "_UNICODE")

if is_mode("debug") then
    add_defines("VM_DEBUG")
elseif is_mode("release") then
    add_defines("VM_RELEASE")
end

if is_plat("windows") then
    local win_defines = {
        "PF_WINDOWS",
        "WIN32_LEAN_AND_MEAN",
        "NOMINMAX"
    }

    add_defines(win_defines)
end

if is_plat("linux") then
    add_defines("PF_LINUX")
end

-- Output directories
set_targetdir("$(projectdir)/bin/$(mode)")
set_objectdir("$(projectdir)/obj/$(mode)/$(name)")
