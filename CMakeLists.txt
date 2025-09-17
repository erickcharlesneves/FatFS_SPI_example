# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico_w CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(FatFS_SPI_example C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

add_subdirectory(libs/FatFs_SPI build)

# Add executable. Default name is the project name, version 0.1

add_executable(FatFS_SPI_example 
    # FatFS_SPI_example.cpp 
    # hw_config.c
    # data_log_demo.c
    # hellotest.c
    # tests/simple.c
    # tests/app4-IO_module_function_checker.c
    # tests/big_file_test.c
    # tests/CreateAndVerifyExampleFiles.c
    # tests/ff_stdio_tests_with_cwd.c
    # main_digikey.c
    testeSPI.c # aqui deu erro spis tudo 00x em curto provável, (medi com mutimetro está zerado também )
    # teste2_CMD0_SPI.c
)

pico_set_program_name(FatFS_SPI_example "FatFS_SPI_example")
pico_set_program_version(FatFS_SPI_example "0.1")

# Generate PIO header
pico_generate_pio_header(FatFS_SPI_example 
    # ${CMAKE_CURRENT_LIST_DIR}/pio/spi.pio
    )

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(FatFS_SPI_example 1)
pico_enable_stdio_usb(FatFS_SPI_example 1)

# Add the standard library to the build
target_link_libraries(FatFS_SPI_example pico_stdlib)

target_compile_options(FatFS_SPI_example PUBLIC -Wall -Wextra -Wno-unused-function -Wno-unused-parameter)

# Add the standard include files to the build
target_include_directories(FatFS_SPI_example PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/FatFs_SPI/ff15/source
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/FatFs_SPI/ff15/include
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/FatFs_SPI/include
)

# Add any user requested libraries
target_link_libraries(FatFS_SPI_example 
        hardware_spi
        hardware_i2c
        hardware_dma
        hardware_pio
        hardware_interp
        hardware_timer
        hardware_watchdog
        hardware_clocks
        pico_cyw43_arch_none
        FatFs_SPI
        hardware_adc
        )

pico_add_extra_outputs(FatFS_SPI_example)

