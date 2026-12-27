cmake_minimum_required(VERSION 3.20)
project(stm32f407_firmware C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(MCU_FLAGS
    -mcpu=cortex-m4
    -mthumb
    -mfpu=fpv4-sp-d16
    -mfloat-abi=hard
)

# Gom tu dong ma nguon tu App + 4 lop kien truc MCAL + Common/Platform
file(GLOB_RECURSE CORE_SOURCES     CONFIGURE_DEPENDS "Core/Src/*.c")
file(GLOB_RECURSE COMMON_SOURCES   CONFIGURE_DEPENDS "Common/*.c" "Platform/*.c")
file(GLOB_RECURSE CONFIG_SOURCES   CONFIGURE_DEPENDS "Config/*.c")
file(GLOB_RECURSE IPMCAL_SOURCES   CONFIGURE_DEPENDS "IP-MCAL/*.c")
file(GLOB_RECURSE IPCHW_SOURCES    CONFIGURE_DEPENDS "IPC_HW/*.c")
file(GLOB_RECURSE CHIP_IP_SOURCES  CONFIGURE_DEPENDS "STM32F407VG_IP/*.c")

add_executable(${PROJECT_NAME}.elf
    ${CORE_SOURCES}
    ${COMMON_SOURCES}
    ${CONFIG_SOURCES}
    ${IPMCAL_SOURCES}
    ${IPCHW_SOURCES}
    ${CHIP_IP_SOURCES}
    startup_stm32f407xx.s
)

# Tu dong nap tat ca thu muc include cua Common, Platform, Config, IP-MCAL, IPC_HW, STM32F407VG_IP
set(ALL_INCLUDE_DIRS "${CMAKE_SOURCE_DIR}/Core/Inc")
file(GLOB CANDIDATE_INC_DIRS LIST_DIRECTORIES true
    "${CMAKE_SOURCE_DIR}/Common"
    "${CMAKE_SOURCE_DIR}/Common/include"
    "${CMAKE_SOURCE_DIR}/Platform"
    "${CMAKE_SOURCE_DIR}/Platform/include"
    "${CMAKE_SOURCE_DIR}/Config/include"
    "${CMAKE_SOURCE_DIR}/Config/*/include"
    "${CMAKE_SOURCE_DIR}/IP-MCAL/*/include"
    "${CMAKE_SOURCE_DIR}/IPC_HW/*/include"
    "${CMAKE_SOURCE_DIR}/STM32F407VG_IP/*/include"
)
foreach(dir ${CANDIDATE_INC_DIRS})
    if(IS_DIRECTORY "${dir}")
        list(APPEND ALL_INCLUDE_DIRS "${dir}")
    endif()
endforeach()

target_include_directories(${PROJECT_NAME}.elf PRIVATE ${ALL_INCLUDE_DIRS})
target_compile_definitions(${PROJECT_NAME}.elf PRIVATE STM32F407xx)

target_compile_options(${PROJECT_NAME}.elf PRIVATE
    ${MCU_FLAGS}
    -Wall -Wextra -Wshadow
    -ffunction-sections -fdata-sections
    $<$<CONFIG:Debug>:-Og -g3>
    $<$<CONFIG:Release>:-O2>
)

target_link_options(${PROJECT_NAME}.elf PRIVATE
    ${MCU_FLAGS}
    -T${CMAKE_SOURCE_DIR}/STM32F407VGTx_FLASH.ld
    -nostartfiles
    -Wl,--gc-sections
    -Wl,-Map=${PROJECT_NAME}.map
    --specs=nano.specs
    --specs=nosys.specs
)

add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_NAME}.bin
    COMMAND ${CMAKE_OBJCOPY} -O ihex   $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_NAME}.hex
    COMMAND ${CMAKE_SIZE} --format=berkeley $<TARGET_FILE:${PROJECT_NAME}.elf>
)
