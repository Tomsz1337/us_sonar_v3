#pragma once

#include <cstdint>
#include <cstddef>
#include <span>
#include "hardware/i2c.h"
#include "hardware/gpio.h"

class I2CHal
{
public:

    I2CHal(i2c_inst_t *i2c, uint32_t baudrate, uint32_t sda_pin, uint32_t scl_pin);

    bool init();
    int read(uint8_t addr, std::span<uint8_t> dst, bool nostop = false, uint32_t timeout_ms = 100);
    int write(uint8_t addr, std::span<const uint8_t> src, bool nostop = false, uint32_t timeout_ms = 100);

private:
    i2c_inst_t *m_i2c_inst;
    uint32_t m_baudrate;
    uint32_t m_sda_pin;
    uint32_t m_scl_pin;
    bool m_initialized;
};