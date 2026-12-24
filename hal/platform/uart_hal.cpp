#include "hal/uart_hal.h"
#include "hardware/uart.h"
#include "hardware/gpio.h"
#include "pico/error.h"

static uart_inst_t* get_uart_instance(uint8_t controller)
{
    switch (controller)
    {
        case 0: return uart0;
        case 1: return uart1;
        default: return nullptr;
    }
}

static uart_parity_t get_uart_parity(UARThal::Parity parity)
{
    switch (parity)
    {
        case UARThal::Parity::None:
            return UART_PARITY_NONE;
        case UARThal::Parity::Even:
            return UART_PARITY_EVEN;
        case UARThal::Parity::Odd:
            return UART_PARITY_ODD;
        default:
            return UART_PARITY_NONE;
    }
}


UARThal::UARThal(const Config &config)
    : m_config(config), m_initialized(false)
{
}

bool UARThal::init()
{
    auto *uart = get_uart_instance(m_config.controller);
    uart_init(uart, m_config.baudrate);
    gpio_set_function(m_config.rx_pin, GPIO_FUNC_UART);
    gpio_set_function(m_config.tx_pin, GPIO_FUNC_UART);
    uart_set_hw_flow(uart, false, false);
    uart_set_format(uart, m_config.data_bits, m_config.stop_bits, get_uart_parity(m_config.parity));

    m_initialized = true;
    return true;
}

bool UARThal::is_readable()
{
    if(!m_initialized) return false;
    return uart_is_readable(get_uart_instance(m_config.controller));
}

bool UARThal::read_byte(uint8_t &byte)
{
    if(!m_initialized) return false;
    auto* uart = get_uart_instance(m_config.controller);
    if(uart_is_readable(uart)) 
    {
        byte = uart_getc(uart);
        return true;
    }

    return false;
}

int UARThal::write(std::span<const uint8_t> data)
{
    if(!m_initialized) return PICO_ERROR_GENERIC;
    uart_write_blocking(get_uart_instance(m_config.controller), data.data(), data.size());
    return static_cast<int>(data.size());
}