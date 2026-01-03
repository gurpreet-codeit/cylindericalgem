# Use the code in this section for standalone projects
cmake_minimum_required(VERSION 3.12 FATAL_ERROR)
project(lem)
if(NOT TARGET Garfield::Garfield)
  find_package(Garfield REQUIRED)
endif()

# ---Build executable------------------------------------------------------------
add_executable(lem lem.C)
target_link_libraries(lem Garfield::Garfield)

# ---Copy all files locally to the build directory-------------------------------
foreach(_file mesh.header mesh.nodes mesh.elements dielectrics.dat gemcell.result)
  configure_file(${_file} ${CMAKE_CURRENT_BINARY_DIR}/${_file} COPYONLY)
endforeach()
