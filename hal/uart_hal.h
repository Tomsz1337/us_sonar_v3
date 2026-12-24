#pragma once

#include <cstdint>
#include <span>

class UARThal
{
public:
    enum class Parity
    {
        None,
        Even,
        Odd
    };

    struct Config
    {
        uint8_t controller;
        uint32_t tx_pin;
        uint32_t rx_pin;
        uint32_t baudrate;
        uint8_t data_bits = 8;
        uint8_t stop_bits = 1;
        Parity parity = Parity::None;
    };

    explicit UARThal(const Config& config);

    bool init();
    bool is_readable();
    bool read_byte(uint8_t &byte);
    int write(std::span<const uint8_t> data);

private:
    Config m_config;
    bool m_initialized;
};