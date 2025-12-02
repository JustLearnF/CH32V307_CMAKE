cmake_minimum_required(VERSION 3.24)
include(${CMAKE_CURRENT_LIST_DIR}/../../CMake/toolchain.cmake)

project(项目名称 LANGUAGES C ASM)

aux_source_directory(${CMAKE_CURRENT_LIST_DIR} SRC)
aux_source_directory(${CMAKE_CURRENT_LIST_DIR}/source SRC)
include_directories(${CMAKE_CURRENT_LIST_DIR}/include)

include(${SDK_ROOT}/CMake/executable.cmake)
