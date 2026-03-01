include(utils)

# ===========================
# multitask static library
# ===========================

add_library(
    multitask
    STATIC
    multitask.h
    multitask.c
)
target_link_libraries(multitask smt32f30x_std_peripherals)

# ===========================
# leds static library
# ===========================

add_library(
    leds
    STATIC
    leds.h
    leds.c
)
target_link_libraries(leds smt32f30x_std_peripherals)

# ===========================
# Scope - executable
# ===========================

add_executable(scope)

target_sources(scope PUBLIC 
    main.c 
    ${CMAKE_CURRENT_SOURCE_DIR}/../stm32-firmware/platform/stm32f30x/startup/startup_stm32f30x.s 
    newlib.c
)

target_link_libraries(scope smt32f30x_std_peripherals c m gcc multitask leds)

target_link_options(scope PUBLIC 
    -T 
    ${CMAKE_CURRENT_SOURCE_DIR}/../stm32-firmware/platform/stm32f30x/startup/stm32f303.ld 
    -nostartfiles
    -nostdlib
)

target_compile_options(
    scope
    PRIVATE
    $<$<COMPILE_LANGUAGE:C>:-std=c11>

    -fstrict-volatile-bitfields
    -ffunction-sections
    -fdata-sections

    -Wl,--gc-sections
    -Werror
    -Wall
    -Wextra
    -Wcast-align
    -Wconversion
    -Wsign-conversion
    -Wlogical-op
    -pedantic
)

generate_hex_file(scope)
generate_binary_file(scope)
