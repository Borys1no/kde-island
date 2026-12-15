# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  "CMakeFiles/kde-island_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/kde-island_autogen.dir/ParseCache.txt"
  "kde-island_autogen"
  )
endif()
