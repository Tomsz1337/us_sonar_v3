#pragma once

#include <cstdint>
#include <cstddef>
#include "hardware/pio.h"
#include "hardware/gpio.h"

class OneWireHal
{
public:

    OneWireHal(PIO pio, uint32_t pin);
    ~OneWireHal();

    bool init();
    bool reset();
    void write_byte(uint8_t byte);
    uint8_t read_byte();
    //static uint32_t crc8(const uint32_t *data, size_t len);

private:
    PIO m_pio;
    uint32_t m_pin;
    int m_offset;
    int m_sm;
    bool m_initialized;

    void program_jmp(uint label_offset);
};