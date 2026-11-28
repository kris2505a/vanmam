target("engine")

local headers = {
  "window.h",
  "native_handle.h"
}

local sources = {
  "window.cpp"
}

add_files(sources)
add_headerfiles(headers)
