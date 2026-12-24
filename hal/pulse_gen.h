#include <cstdint>
#include <cstddef>
#include "hardware/pio.h"
#include "pulse_gen.pio.h"

class PulseGenHal
{
public:
    struct Config
    {
        PIO pio;
        uint pin;
        uint32_t freqHz;
        uint32_t nPulses;
    };

    PulseGenHal(PIO pio, uint32_t pin, uint32_t freqHz, uint32_t nPulses);
    ~PulseGenHal();
    
    bool init();
    bool start();

private:
    PIO m_pio;
    uint32_t m_pin;
    uint32_t m_freqHz;
    uint32_t m_nPulses;
    int m_sm;
    int m_offset;
    bool m_initialized;
};