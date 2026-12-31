#pragma once

#include <cstddef>
#include <cstdint>
#include "pico/time.h"
#include "hardware/gpio.h"

class MECHANICAL_KEYBOARD 
{
public:
/*Descomposicion:
    1.- Inicializacion del Pin.
    2.- Leer estados del Pin.
    3.- Actualizar Estado del pin.
    4.- SI el pin esta presionado*/

    //1.- Inicializacion del Pin.
    MECHANICAL_KEYBOARD(uint8_t pin, uint32_t debounce_ms = 20, bool active_low = true);
    void init();
    //3.- Actualizar Estado del pin.
    bool update();
    //4.- SI el pin esta presionado
    bool is_pressed();

private:
    //2.- Leer estados del Pin.
    bool read_btn() const;

    uint8_t  pin_;
    uint32_t debounce_ms_;
    bool     active_low_;
    bool     ultima_lectura_;
    bool     estado_reportado_;
    uint32_t ultimo_cambio_ms_;
};