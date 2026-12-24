#pragma once

#include <cstdint>
#include <cstddef>
#include "hardware/dma.h"

class AdcDmaHal
{
public:

    AdcDmaHal(uint32_t channel, uint32_t pin, float sampleRate);
    ~AdcDmaHal();

    bool init();
    bool read(uint16_t *buffer, size_t count);
    bool isBusy() const;

private:
    static void dma_irq_handler();

    static AdcDmaHal *s_instance;
    uint32_t m_channel;
    uint32_t m_pin;
    float m_sampleRate;
    float clkdiv;
    int m_dma_chan;
    dma_channel_config m_dma_cfg;
    bool m_initialized;
    bool m_busy;
};