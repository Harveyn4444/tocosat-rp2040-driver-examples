 cmake_minimum_required(VERSION 3.18)

include(pico_sdk_import.cmake)

# Replace PROJECT_NAME
project(ads1115 C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(${PROJECT_NAME}
    main.c
    #../tocosat-rp2040-drivers/ads1115.c
    inc/ads1115.c
    )

target_include_directories(${PROJECT_NAME} PRIVATE
    inc
    )

target_link_libraries(${PROJECT_NAME}
    pico_stdlib
    hardware_i2c
    )

pico_enable_stdio_usb(${PROJECT_NAME} 1)
pico_enable_stdio_uart(${PROJECT_NAME} 0)

pico_add_extra_outputs(${PROJECT_NAME})