# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\NaryExplorerU_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\NaryExplorerU_autogen.dir\\ParseCache.txt"
  "NaryExplorerU_autogen"
  )
endif()
