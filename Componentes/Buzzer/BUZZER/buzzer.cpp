#include "buzzer.hpp"

BUZZER::BUZZER(uint8_t pin)
    :   pin_(pin),
        slice_(0)
        {}

void BUZZER::init()
{
    gpio_set_function(pin_, GPIO_FUNC_PWM);
    slice_  = pwm_gpio_to_slice_num(pin_);
    pwm_config config = pwm_get_default_config();
    pwm_config_set_clkdiv(&config, 125.0f);
    pwm_init(slice_, &config, true);
}

void BUZZER::play_note(uint32_t freq_hz)
{
    if (freq_hz == 0)
    {
        pwm_set_gpio_level(pin_, 0);
        return;
    }
    uint32_t wrap = static_cast<uint16_t>((1000000/freq_hz) - 1u);
    pwm_set_wrap(slice_, wrap);
    pwm_set_gpio_level(pin_, (wrap + 1u) / 2u);
    
}