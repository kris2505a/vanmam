target("engine")
local headers = {
  "input/input_code.h",

  "logger/log.h",

  "types/error.h",
  "types/result.h",
  "types/types.h",
  "types/error.h",
  "event/event.h",
  "event/dispatcher.h",

  "core.h"
}

local sources = {
  "logger/log.cpp"
}

add_defines("VM_SHARED_BUILD")

add_files(sources)
add_headerfiles(headers)
