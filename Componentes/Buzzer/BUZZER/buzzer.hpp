#pragma once

#include <cstdint>
#include "pico/stdlib.h"
#include <hardware/pwm.h>

class BUZZER
{
public:
    BUZZER(uint8_t pin);

    void init();

    void play_note(uint32_t freq_hz);

private:
    uint8_t pin_;
    uint8_t slice_;
};