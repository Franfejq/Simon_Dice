#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include <cstdint>
#include "led.hpp"

constexpr uint8_t PWM_PIN = 25;

int main()
{
    stdio_init_all();
    
    LED Led_1(PWM_PIN);

    Led_1.init();

    Led_1.ON();
    sleep_ms(500);
    Led_1.OFF();
    sleep_ms(500);

    while (true) 
    {

        for (int duty = 0; duty <= 1000; duty += 10) 
        {
            Led_1.setBrightness(static_cast<uint16_t>(duty));
            sleep_ms(10);
        }
        for (int duty = 1000; duty >= 0; duty -= 10) 
        {
            Led_1.setBrightness(static_cast<uint16_t>(duty));
            sleep_ms(10);
        }
    }
}
