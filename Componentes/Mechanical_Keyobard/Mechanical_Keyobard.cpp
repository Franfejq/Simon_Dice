#include <cstdio>
#include <cstdint>
#include "pico/stdlib.h"

constexpr uint kBtn = 10;
constexpr uint32_t kDebounceMs = 20;

int main()
{
    stdio_init_all();

    /*1.-Inicializamos como entrada Pull-Up al pin 10 y tambien al ledPin integrado en la placa*/
    //GPIO-BUTTON
    gpio_init(kBtn); //Inicialiamos el pin 10 como gpio
    gpio_set_dir(kBtn, GPIO_IN); //Lo establecemos como entrada
    gpio_pull_up(kBtn); //Le activamos el Pull-Up

    //GPIO-LED
    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT); //Lo establecemos como entrada

    bool estado_reportado = false;
    bool ultima_lectura = false;
    uint32_t ultimo_cambio_ms = 0;

    while (true) 
    {
        /* 2. Lectura invertida por configuración Pull-Up (0V -> Activo) */
        bool lectura_actual = !gpio_get(kBtn);
        uint32_t ahora_ms = to_ms_since_boot(get_absolute_time());

        /* 3.- Reiniciamos ventana de debounce si hubo fluctuacion mecanica */
        if (lectura_actual != ultima_lectura)
        {
            ultimo_cambio_ms = ahora_ms;
            ultima_lectura = lectura_actual;
        }

        // 4. Validar estado estable y reportar solo cuando cambie
        if ((ahora_ms - ultimo_cambio_ms) >= kDebounceMs)
        {
            if (lectura_actual != estado_reportado)
            {
                estado_reportado = lectura_actual;
                if (estado_reportado)
                {
                    std::printf("Boton GP%u: ACTIVO\n", kBtn);
                    gpio_put(PICO_DEFAULT_LED_PIN, true);
                }
                else
                {
                    std::printf("Boton GP%u: INACTIVO\n", kBtn);
                    gpio_put(PICO_DEFAULT_LED_PIN, false);
                }
            }
            
        }

    }
}
