# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\MFP_Front_loader_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\MFP_Front_loader_autogen.dir\\ParseCache.txt"
  "MFP_Front_loader_autogen"
  )
endif()
