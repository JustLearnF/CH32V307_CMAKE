# 该构建文件用于构建Peripheral外设库
# 生成libperipheral.a文件后，请将其移动至Peripheral/lib目录下
cmake_minimum_required(VERSION 3.24)
# 设置工具链
include(${CMAKE_CURRENT_LIST_DIR}/CMake/toolchain.cmake)

project(peripheral LANGUAGES C)
# 设置源文件
aux_source_directory(${CMAKE_CURRENT_LIST_DIR}/Peripheral/src PSRC)
aux_source_directory(${CMAKE_CURRENT_LIST_DIR}/Core CSRC)
aux_source_directory(${CMAKE_CURRENT_LIST_DIR}/Debug DSRC)
set(SRC ${PSRC} ${CSRC} ${DSRC})
add_compile_options(-march=rv32imac -mabi=ilp32 -msmall-data-limit=8 -mno-save-restore -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -Wunused -Wuninitialized -g)
# 设置目标
include_directories(${SDK_ROOT}/Peripheral/inc ${SDK_ROOT}/Core ${SDK_ROOT}/Debug)
add_library(${PROJECT_NAME} ${SRC})
