#include "led.hpp"
#include "hardware/gpio.h"
#include "hardware/pwm.h"

namespace
{
    constexpr float PWM_CLKDIV  = 125.0f;
    constexpr uint16_t PWM_WRAP = 999;
    constexpr uint16_t MAX_DUTY = PWM_WRAP + 1u;
}

LED::LED(uint8_t pin)
    : pin_(pin)
    {}

void LED::init()
{
    gpio_set_function(pin_, GPIO_FUNC_PWM);
    uint8_t slice_num = pwm_gpio_to_slice_num(pin_);
    pwm_config config = pwm_get_default_config();
    pwm_config_set_clkdiv(&config, PWM_CLKDIV);
    pwm_config_set_wrap(&config, PWM_WRAP);
    pwm_init(slice_num, &config, true);
}

void LED::on()
{
    pwm_set_gpio_level(pin_, MAX_DUTY);
}

void LED::off()
{
    pwm_set_gpio_level(pin_, 0);
}

void LED::set_brightness(uint16_t duty)
{
    if(duty > MAX_DUTY)
        duty = MAX_DUTY;
    pwm_set_gpio_level(pin_, duty);
}