#include "hal/spi_hal.h"
#include "pico/error.h"
#include "hardware/gpio.h"
#include "hardware/spi.h"

static spi_inst_t* get_spi_instance(uint8_t controller)
{
    switch (controller)
    {
        case 0: return spi0;
        case 1: return spi1;
        default: return nullptr;
    }
}

static bool get_spi_mode(SPIhal::SpiMode mode, spi_cpol_t &cpol, spi_cpha_t &cpha)
{
    switch (mode)
    {
        case SPIhal::SpiMode::Mode0:
            cpol = SPI_CPOL_0;
            cpha = SPI_CPHA_0;
            break;
        case SPIhal::SpiMode::Mode1:
            cpol = SPI_CPOL_0;
            cpha = SPI_CPHA_1;
            break;
        case SPIhal::SpiMode::Mode2:
            cpol = SPI_CPOL_1;
            cpha = SPI_CPHA_0;
            break;
        case SPIhal::SpiMode::Mode3:
            cpol = SPI_CPOL_1;
            cpha = SPI_CPHA_1;
            break;
        default:
            return false;
    }
    return true;
}



SPIhal::SPIhal(const Config &config) 
    : m_config(config), m_initialized(false)
{
}

bool SPIhal::init() 
{
    spi_inst_t *spi = get_spi_instance(m_config.controller);
    spi_cpol_t cpol;
    spi_cpha_t cpha;
    if (!get_spi_mode(m_config.mode, cpol, cpha)) return false;
    spi_init(spi, m_config.baudrate);
    spi_set_format(spi, m_config.data_bits, cpol, cpha, m_config.order == SPIhal::SpiBitOrder::MsbFirst
                    ? SPI_MSB_FIRST : SPI_LSB_FIRST);
    
    gpio_set_function(m_config.sck_pin, GPIO_FUNC_SPI);
    gpio_set_function(m_config.miso_pin, GPIO_FUNC_SPI);
    gpio_set_function(m_config.mosi_pin, GPIO_FUNC_SPI);
    
    gpio_init(m_config.csn_pin);
    gpio_set_dir(m_config.csn_pin, true);
    gpio_put(m_config.csn_pin, true);

    m_initialized = true;
    return true;
}

int SPIhal::write(std::span<const uint8_t> txBuff)
{
    if(!m_initialized) return PICO_ERROR_GENERIC;
    
    gpio_put(m_config.csn_pin, false);
    int bytes_transferred = spi_write_blocking(get_spi_instance(m_config.controller), txBuff.data(), txBuff.size());
    gpio_put(m_config.csn_pin, true);  
    
    return bytes_transferred;
}

int SPIhal::read(std::span<const uint8_t> txBuff, std::span<uint8_t> rxBuff)
{
    if(!m_initialized || (rxBuff.size() != txBuff.size())) return PICO_ERROR_GENERIC;

    gpio_put(m_config.csn_pin, false);
    int bytes_transferred = spi_write_read_blocking(get_spi_instance(m_config.controller), txBuff.data(), rxBuff.data(), txBuff.size());
    gpio_put(m_config.csn_pin, true);  
    
    return bytes_transferred;
}

int SPIhal::read(uint8_t repeated_tx_data, std::span<uint8_t> rxBuff)
{
    if(!m_initialized) return PICO_ERROR_GENERIC;

    gpio_put(m_config.csn_pin, false);
    int bytes_transferred = spi_read_blocking(get_spi_instance(m_config.controller), repeated_tx_data, rxBuff.data(), rxBuff.size());
    gpio_put(m_config.csn_pin, true);  
    
    return bytes_transferred;
}