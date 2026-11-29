includes("deps/glfw")
target("engine")
  

  local headers = {
    "window.h",
  }

  local sources = {
    "window.cpp"
  }


  -- if is_plat("windows") then
  --   table.insert(headers, "windows/win32_window.h")
  --   table.insert(sources, "windows/win32_window.cpp")
  -- elseif is_plat("linux") then
  --   table.insert(headers, "linux/x11_window.h")
  --   table.insert(sources, "linux/x11_window.cpp")
  -- end

  add_deps("GLFW")

  add_files(sources)
  add_headerfiles(headers)