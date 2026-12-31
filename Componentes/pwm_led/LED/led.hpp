#pragma once
#include <cstdint>

class LED
{
public:
    LED(uint8_t pin);
    void init();
    void ON();
    void OFF();
    void setBrightness(uint16_t duty);

private:
    uint8_t pin_;
};