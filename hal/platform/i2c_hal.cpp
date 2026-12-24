#include "hal/i2c_hal.h"
#include "pico/error.h" 

I2CHal::I2CHal(i2c_inst_t *i2c, uint32_t baudrate, uint32_t sda_pin, uint32_t scl_pin)
    : m_i2c_inst(i2c), m_baudrate(baudrate), m_sda_pin(sda_pin), 
      m_scl_pin(scl_pin), m_initialized(false) 
{
}


bool I2CHal::init() 
{
    i2c_init(m_i2c_inst, m_baudrate);
    gpio_set_function(m_sda_pin, GPIO_FUNC_I2C);
    gpio_set_function(m_scl_pin, GPIO_FUNC_I2C);
    gpio_pull_up(m_sda_pin);
    gpio_pull_up(m_scl_pin);

    m_initialized = true;
    return true;
}

int I2CHal::read(uint8_t addr, std::span<uint8_t> dst, bool nostop, uint32_t timeout_ms) 
{
    if(!m_initialized) return PICO_ERROR_GENERIC;
    return i2c_read_timeout_us(m_i2c_inst, addr, dst.data(), dst.size(), nostop, timeout_ms * 1000);
}

int I2CHal::write(uint8_t addr, std::span<const uint8_t> src, bool nostop, uint32_t timeout_ms) 
{
    if(!m_initialized) return PICO_ERROR_GENERIC;

    return i2c_write_timeout_us(m_i2c_inst, addr, src.data(), src.size(), nostop, timeout_ms * 1000);
}