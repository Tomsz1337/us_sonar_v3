#include "hal/adc_dma_hal.h"
#include "hardware/gpio.h"
#include "hardware/irq.h"
#include "hardware/adc.h"
#include "hardware/dma.h"

AdcDmaHal::AdcDmaHal(uint32_t channel, uint32_t pin, float sampleRate)
    : m_channel(channel),
      m_pin(pin),
      m_sampleRate(sampleRate),
      m_dma_chan(-1),
      m_initialized(false),
      m_busy(false)
{
    clkdiv = (48000000.0f / m_sampleRate) - 1.0f;
    if (clkdiv < 0.0f)
    {
        clkdiv = 0.0f;
    }
}

AdcDmaHal::~AdcDmaHal()
{
    if (m_dma_chan >= 0)
    {
        dma_channel_set_irq0_enabled(m_dma_chan, false);
        dma_channel_abort(m_dma_chan);
        dma_channel_unclaim(m_dma_chan);
    }

    if (s_instance == this)
    {
        s_instance = nullptr;
    }
}

void AdcDmaHal::dma_irq_handler()
{
    if (s_instance != nullptr && s_instance->m_dma_chan >= 0)
    {
        if (dma_hw->ints0 & (1u << s_instance->m_dma_chan))
        {
            dma_hw->ints0 = (1u << s_instance->m_dma_chan);
            s_instance->m_busy = false;
            adc_run(false);
            adc_fifo_drain();
        }
    }
}

bool AdcDmaHal::init()
{
    m_dma_chan = dma_claim_unused_channel(false);
    if (m_dma_chan < 0)
    {
        return false;
    }

    adc_init();
    adc_gpio_init(m_pin);
    adc_fifo_setup(true, true, 1, false, false);

    m_dma_cfg = dma_channel_get_default_config(m_dma_chan);
    channel_config_set_transfer_data_size(&m_dma_cfg, DMA_SIZE_16);
    channel_config_set_read_increment(&m_dma_cfg, false);
    channel_config_set_write_increment(&m_dma_cfg, true);
    channel_config_set_dreq(&m_dma_cfg, DREQ_ADC);

    s_instance = this;
    dma_channel_set_irq0_enabled(m_dma_chan, true);
    irq_set_exclusive_handler(DMA_IRQ_0, AdcDmaHal::dma_irq_handler);
    irq_set_enabled(DMA_IRQ_0, true);

    m_initialized = true;
    return true;
}

bool AdcDmaHal::read(uint16_t *buffer, size_t count)
{
    if (!m_initialized || buffer == nullptr || count == 0 || m_busy)
    {
        return false;
    }

    adc_select_input(m_channel);

    adc_set_clkdiv(clkdiv);
    dma_channel_configure(
        m_dma_chan,
        &m_dma_cfg,
        buffer,
        &adc_hw->fifo,
        count,
        false
    );
    m_busy = true;
    dma_channel_start(m_dma_chan);
    adc_run(true);

    return true;
}

bool AdcDmaHal::isBusy() const
{
    return m_busy;    
}
