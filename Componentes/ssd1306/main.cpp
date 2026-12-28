#include <cstddef>
#include <cstdint>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "ssd1306.hpp"

#define I2C_PORT i2c0
#define I2C_SDA  16
#define I2C_SCL  17


int main() {
    stdio_init_all();

    i2c_init(I2C_PORT, 400 * 1000);
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);
 
    // static: guarda el objeto (~1 KB) en RAM general y no satura la pila de 2 KB de la Pico
    static SSD1306 oled(I2C_PORT, 0x3C, 128, 32);

    oled.init();

    const char* mensaje = "HOLA DANNA";
    constexpr int16_t start_x = 24; // Centrado aprox. en 128 px (10 chars * 8 px = 80 px)
    constexpr int16_t start_y = 8;  // Página 1 (múltiplo de 8)

    while (true)
    {
        int16_t x = start_x;        
        for (int i = 0; mensaje[i] != '\0'; i++)
        {
            oled.write_char(x, start_y, mensaje[i]);
            oled.draw();
            sleep_ms(120);
            x += 8;
        }
        sleep_ms(1000);
        for (int i = 9; i >= 0; i--)
        {
            x -= 8;
            oled.write_char(x, start_y, ' ');
            oled.draw();
            sleep_ms(80);
        }
        sleep_ms(1000);        

    }
}