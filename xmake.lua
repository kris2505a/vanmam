set_project("vanmam")
set_version("0.1.0")
set_languages("c++23")

-- Prevent xmake from auto-probing external toolchains/SDKs
add_rules("mode.debug", "mode.release")
add_rules("plugin.compile_commands.autoupdate", {
    outputdir = "."
})

add_defines("_UNICODE", "UNICODE")
if is_mode("debug") then
    add_defines("VM_DEBUG")
elseif is_mode("release") then
    add_defines("VM_RELEASE")
end

add_cxflags("/W4", "/wd4251", "/wd4273", { tools = "clang" })
includes("engine")
includes("sandbox")
