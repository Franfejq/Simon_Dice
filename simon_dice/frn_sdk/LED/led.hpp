#pragma once
#include <cstdint>

class LED
{
public:
    LED(uint8_t pin);
    void init();
    void on();
    void off();
    void set_brightness(uint16_t duty);

private:
    uint8_t pin_;
};