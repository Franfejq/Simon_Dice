#include "mechanical_keyboard.hpp"

MECHANICAL_KEYBOARD::MECHANICAL_KEYBOARD(uint8_t pin, uint32_t debounce_ms, bool active_low)
    :   pin_(pin),
        debounce_ms_(debounce_ms),
        active_low_(active_low),
        ultima_lectura_(false),
        estado_reportado_(false),
        ultimo_cambio_ms_(0){}

void MECHANICAL_KEYBOARD::init()
{
    gpio_init(pin_);
    gpio_set_dir(pin_, GPIO_IN);

    if(active_low_)
    {
        gpio_pull_up(pin_);
    }
    else
    {
        gpio_pull_down(pin_);
    }

    bool lectura_actual = read_btn();
    ultima_lectura_ = lectura_actual;
    estado_reportado_ = lectura_actual;
    ultimo_cambio_ms_ = to_ms_since_boot(get_absolute_time());   
}

bool MECHANICAL_KEYBOARD::read_btn() const
{
    bool level = gpio_get(pin_);
    return active_low_ ? !level : level;
}

bool MECHANICAL_KEYBOARD::update()
{
    bool lectura_actual = read_btn();
    uint32_t ahora_ms = to_ms_since_boot(get_absolute_time());

    if ((lectura_actual != ultima_lectura_))
    {
        ultimo_cambio_ms_ = ahora_ms;
        ultima_lectura_ = lectura_actual;
    }

    if ((ahora_ms - ultimo_cambio_ms_) >= debounce_ms_)
    {
        if (lectura_actual != estado_reportado_)
        {
            estado_reportado_ = lectura_actual;
            return estado_reportado_;
        }
        
    }
    
    return false;

}

bool MECHANICAL_KEYBOARD::is_pressed()  
{
    return estado_reportado_;
}