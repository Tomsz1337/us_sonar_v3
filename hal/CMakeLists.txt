add_library(hal
    ${CMAKE_CURRENT_LIST_DIR}/platform/i2c_hal.cpp
    ${CMAKE_CURRENT_LIST_DIR}/platform/spi_hal.cpp
    ${CMAKE_CURRENT_LIST_DIR}/platform/uart_hal.cpp
    ${CMAKE_CURRENT_LIST_DIR}/platform/onewire_hal.cpp
    ${CMAKE_CURRENT_LIST_DIR}/platform/pulse_gen.cpp
    ${CMAKE_CURRENT_LIST_DIR}/platform/adc_dma_hal.cpp
)

pico_generate_pio_header(hal ${CMAKE_CURRENT_LIST_DIR}/platform/onewire.pio)
pico_generate_pio_header(hal ${CMAKE_CURRENT_LIST_DIR}/platform/pulse_gen.pio)

target_include_directories(hal PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_BINARY_DIR}
)

target_link_libraries(hal PUBLIC
    pico_stdlib
    hardware_i2c
    hardware_gpio
    hardware_spi
    hardware_uart
    hardware_pio
    hardware_adc
    hardware_dma
)