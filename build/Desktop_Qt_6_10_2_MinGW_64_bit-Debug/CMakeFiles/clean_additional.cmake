# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\FUCKINGKILLME_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\FUCKINGKILLME_autogen.dir\\ParseCache.txt"
  "FUCKINGKILLME_autogen"
  )
endif()
