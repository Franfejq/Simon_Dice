#include <cstdint>
#include <cstdio>
#include <array>
#include "pico/stdlib.h"
#include "hardware/i2c.h"

#define I2C_PORT i2c0
#define I2C_SDA 16
#define I2C_SCL 17
 
constexpr uint8_t I2C_ADDR = 0x3C; // Usa 0x3D si tu módulo tiene el jumper cambiado
constexpr uint8_t WIDTH    = 128;
constexpr uint8_t HEIGHT   = 32;
constexpr uint8_t PAGES    = HEIGHT / 8;    

namespace ssd1306 {


    /*1.- Etiquetas de control I2C */
    enum class Control : uint8_t
    {
        Cmd = 0x00, //Lo que sigue son comandos
        Draw = 0x40 //Lo que sigue son pixeles directo a la memoria de imagen
    };

    /* 2.- Comandos propios del chip SSD1306*/

    enum class Cmd : uint8_t {
        DisplayOff         = 0xAE,
        DisplayOn          = 0xAF,
        SetMuxRatio        = 0xA8,
        SetDisplayOffset   = 0xD3,
        SetStartLine       = 0x40,
        SetSegRemap        = 0xA1,
        SetComScanDec      = 0xC8,
        SetComPins         = 0xDA,
        SetContrast        = 0x81,
        DisplayAllOnResume = 0xA4,
        NormalDisplay      = 0xA6,
        SetClockDiv        = 0xD5,
        SetPrecharge       = 0xD9,
        SetVcomDeselect    = 0xDB,
        SetMemoryMode      = 0x20,
        SetColAddr         = 0x21,
        SetPageAddr        = 0x22,
        DeactivateScroll   = 0x2E,
        ChargePump         = 0x8D,
    };
    /*3.- Arreglo de inicializacón */ 

    constexpr uint8_t init_128x32[] = 
    {
        static_cast<uint8_t>(Cmd::DisplayOff),
        static_cast<uint8_t>(Cmd::SetMuxRatio),        0x1F,
        static_cast<uint8_t>(Cmd::SetDisplayOffset),   0x00,
        static_cast<uint8_t>(Cmd::SetStartLine),
        static_cast<uint8_t>(Cmd::SetMemoryMode),      0x00,
        static_cast<uint8_t>(Cmd::SetSegRemap),
        static_cast<uint8_t>(Cmd::SetComScanDec),
        static_cast<uint8_t>(Cmd::SetComPins),         0x02,
        static_cast<uint8_t>(Cmd::SetContrast),        0x7F,
        static_cast<uint8_t>(Cmd::DisplayAllOnResume),
        static_cast<uint8_t>(Cmd::NormalDisplay),
        static_cast<uint8_t>(Cmd::SetClockDiv),        0x80,
        static_cast<uint8_t>(Cmd::ChargePump),         0x14,
    };

    
    /*4.- Modulo de comandos: agrega 0x00 y envía */
    void send_cmd(i2c_inst_t* i2c, uint8_t addr, const uint8_t* cmds, int len)
    {
        uint8_t buf[len + 1]; //Asignamos un buffer que sera el que se le enviara al SSD1306
        buf[0] = static_cast<uint8_t>(Control::Cmd); //En la primer casilla se le inidicara que se le enviara un comando
        //Recorremos el arreglo guardando los comandos a enviar en el buffer que asignamos estaticamente
        for (int i = 0; i < len; i++)
        {
            buf[i + 1] = cmds[i];
        }
        i2c_write_blocking(i2c, addr, buf, len + 1, false); //Enviamos nuestro buffer con los comandos ya listos
    }

    /*5.- Módulo de dibujo(Draw): fijamos el rango y enviamos los píxeles*/ 
    void draw(i2c_inst_t* i2c, uint8_t addr, const uint8_t* data, int len)
    {
        const uint8_t rango[] = {
            static_cast<uint8_t>(Cmd::SetColAddr),  0, WIDTH -1,
            static_cast<uint8_t>(Cmd::SetPageAddr), 0, PAGES - 1
        };
        send_cmd(i2c, addr, rango, sizeof(rango));

        uint8_t buf[len + 1];
        buf[0] = static_cast<uint8_t>(Control::Draw);
        for (int i = 0; i < len; i++) 
        {
            buf[i + 1] = data[i];
        }
        i2c_write_blocking(i2c, addr, buf, len + 1, false);
    }
    /*6.- Módulo de limpieza de pantalla*/
    void clear(i2c_inst_t* i2c, uint8_t addr)
    {
        const uint8_t rango[] = {
            static_cast<uint8_t>(Cmd::SetColAddr),  0, WIDTH - 1,
            static_cast<uint8_t>(Cmd::SetPageAddr), 0, PAGES - 1
        };
        send_cmd(i2c, addr, rango, sizeof(rango));
        // Byte 0 = 0x40 (Control::Draw), los 512 bytes siguientes = 0x00.
        // Al ser static const se guarda en Flash y no ocupa pila (stack).
        static const uint8_t ceros[WIDTH * PAGES + 1] = {
            static_cast<uint8_t>(Control::Draw)
        };
        i2c_write_blocking(i2c, addr, ceros, sizeof(ceros), false);
    }

    /*7.- Módulo de inicialización */
    void init(i2c_inst_t* i2c, uint8_t addr)
    {
        sleep_ms(100);
        send_cmd(i2c, addr, init_128x32, sizeof(init_128x32));
        clear(i2c, addr);//Una vez mandamos la secuencia de inicio limpiamos la memoria con puros ceros
        const uint8_t on = static_cast<uint8_t>(Cmd::DisplayOn); //Al final prendemos
        send_cmd(i2c, addr, &on, 1);
        sleep_ms(100);
    }
    
    // Enciende un solo píxel (x, y) dentro de tu arreglo de 512 bytes
    void set_pixel(uint8_t* buffer, int x, int y) {
        if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
            return; // Fuera de la pantalla: no hacemos nada
        }

        int page  = y / 8;
        int index = x + (page * 128);
        int bit   = y % 8;

        buffer[index] |= (1 << bit);
    }

}


int main()
{
    stdio_init_all();

    // I2C Initialisation. Using it at 400Khz.
    i2c_init(I2C_PORT, 400*1000);
    
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    uint8_t pantalla[512] = {};

    ssd1306::set_pixel(pantalla, 127, 31);
    ssd1306::set_pixel(pantalla, 0,0);
    //Punto medio
    ssd1306::set_pixel(pantalla, 63, 15);
    ssd1306::set_pixel(pantalla, 127,0);
    ssd1306::set_pixel(pantalla, 0,31);
    
    //Inicializamos la pantalla
    ssd1306::init(I2C_PORT, I2C_ADDR);
    //Mostramos una franja 
    ssd1306::draw(I2C_PORT, I2C_ADDR, pantalla, sizeof(pantalla));
}
