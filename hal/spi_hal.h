#pragma once

#include <cstdint>
#include <span>

class SPIhal
{
    public:
        enum class SpiMode
        {
            Mode0,
            Mode1,
            Mode2,
            Mode3
        };
        enum class SpiBitOrder
        {
            MsbFirst,
            LsbFirst
        };
        struct Config
        {
            uint8_t controller;
            uint32_t baudrate;
            uint8_t data_bits;
            SpiMode mode;
            SpiBitOrder order;

            uint32_t sck_pin;
            uint32_t miso_pin;
            uint32_t mosi_pin;
            uint32_t csn_pin;
        };
        SPIhal(const Config &config);

        bool init();
        int write(std::span<const uint8_t> txBuff);
        int read(std::span<const uint8_t> txBuff, std::span<uint8_t> rxBuff);
        int read(uint8_t repeated_tx_data, std::span<uint8_t> rxBuff);

    private:
    
        Config m_config;
        bool m_initialized;

};