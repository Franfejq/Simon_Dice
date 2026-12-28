#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include <cstdint>

constexpr uint8_t PWM_PIN = 25;

int main()
{
    stdio_init_all();
    gpio_set_function(PWM_PIN, GPIO_FUNC_PWM);

    uint8_t slice_num = pwm_gpio_to_slice_num(PWM_PIN);
    uint8_t chan = pwm_gpio_to_channel(PWM_PIN);

    // 1 kHz con resolución de 0 a 1000:
    // Pico  (RP2040, 125 MHz): clkdiv = 125.0f
    // Pico 2 (RP2350, 150 MHz): clkdiv = 150.0f
    pwm_config config = pwm_get_default_config();
    pwm_config_set_clkdiv(&config, 125.0f);
    pwm_config_set_wrap(&config, 999);
    pwm_init(slice_num, &config, true);
    while (true) 
    {
        for (int duty = 0; duty <= 1000; duty += 10) 
        {
            pwm_set_gpio_level(PWM_PIN, duty);
            sleep_ms(10);
        }
        for (int duty = 1000; duty >= 0; duty -= 10) 
        {
            pwm_set_gpio_level(PWM_PIN, duty);
            sleep_ms(10);
        }
    }
}
