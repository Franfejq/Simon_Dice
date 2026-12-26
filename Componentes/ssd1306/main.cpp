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
 
    int i = 0, j = 0;
    // static: guarda el objeto (~1 KB) en RAM general y no satura la pila de 2 KB de la Pico
    static SSD1306 oled(I2C_PORT, 0x3C, 128, 32);

    oled.init();
    oled.write_string(0,0, "HOLA DANNA");
    oled.draw();
    while (true) 
    {
        
        
    }
}