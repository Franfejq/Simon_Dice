#include <stdio.h>
#include "pico/stdlib.h"

#define BTN_PIN 10
#define DEBOUNCE_MS 20

int main()
{
    stdio_init_all();

    /*1.-Inicializamos como entrada Pull-Up al pin 10*/
    gpio_init(BTN_PIN); //Inicialiamos el pin 10 como gpio
    gpio_set_dir(BTN_PIN, GPIO_IN); //Lo establecemos como salida
    gpio_pull_up(BTN_PIN); //Le activamos el Pull-Up

    bool estado_reportado = false;
    bool ultima_lectura = false;
    uint32_t ultimo_cambio_ms = 0;

    while (true) 
    {
        // 2. Lectura invertida por configuración Pull-Up (0V -> Activo)
        bool lectura_actual = !gpio_get(BTN_PIN);
        uint32_t ahora_ms = to_ms_since_boot(get_absolute_time());

        // 3.- Reiniciamos ventana de debounce si hubo fluctuacion mecanica
        if (lectura_actual != ultima_lectura)
        {
            ultimo_cambio_ms = ahora_ms;
            ultima_lectura = lectura_actual;
        }

        // 4. Validar estado estable y reportar solo cuando cambie
        if ((ahora_ms - ultimo_cambio_ms) >= DEBOUNCE_MS)
        {
            if (lectura_actual != estado_reportado)
            {
                estado_reportado = lectura_actual;
                if (estado_reportado)
                {
                    printf("Boton GP%d: ACTIVO\n", BTN_PIN);
                }
                else
                {
                    printf("Boton GP%d: INACTIVO\n", BTN_PIN);
                }   
            }   
        }        
    }
}