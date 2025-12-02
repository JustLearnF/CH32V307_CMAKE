include_directories(${SDK_ROOT}/Peripheral/inc ${SDK_ROOT}/Core ${SDK_ROOT}/Debug)
set(CMAKE_C_FLAGS "-march=rv32imac -mabi=ilp32 -msmall-data-limit=8 -mno-save-restore -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -Wunused -Wuninitialized -g")
set(CMAKE_ASM_FLAGS "-march=rv32imac -mabi=ilp32")
add_link_options(-T${SDK_ROOT}/Ld/Link.ld -nostartfiles -Xlinker --gc-sections --specs=nano.specs --specs=nosys.specs)
link_libraries(${SDK_ROOT}/Peripheral/lib/libperipheral.a)
set(REAL_SRC ${SRC} ${SDK_ROOT}/Startup/startup_ch32v30x_D8C.S)
add_executable(${PROJECT_NAME} ${REAL_SRC} )

add_custom_command(
  TARGET
    ${PROJECT_NAME}
  POST_BUILD
  COMMAND 
    ${COMPILER_SUFFIX}objcopy -O binary ${PROJECT_NAME} ${PROJECT_NAME}.bin
  COMMENT 
  "Generate binary file." 
)

if(TUB_ENABLED)
  message(STATUS "tinyusb enabled!")
  include(${Tinyusb_path}/src/CMakeLists.txt)
  tinyusb_target_add(${PROJECT_NAME})
endif()
