# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles/school_project_hotel_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/school_project_hotel_autogen.dir/ParseCache.txt"
  "school_project_hotel_autogen"
  )
endif()
