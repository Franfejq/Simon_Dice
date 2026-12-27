#include <cstdio>
#include <cstdint>
#include "pico/stdlib.h"
#include "mechanical_keyboard.hpp"

constexpr uint kBtn = 10;
constexpr uint32_t kDebounceMs = 20;

int main()
{
    stdio_init_all();
    
    MECHANICAL_KEYBOARD Btn_1(kBtn, kDebounceMs, true);

    Btn_1.init();
    //GPIO-LED
    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT); //Lo establecemos como entrada

    while (true) 
    {
        if (Btn_1.update())
        {
            printf("Boton 1 presionado (GPIO%u)\n", kBtn);
        }
        
    }
}
