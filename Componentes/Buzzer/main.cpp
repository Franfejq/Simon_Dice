#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "buzzer.hpp"
#include <cstdint>

constexpr uint8_t BUZZER_PIN = 18;


int main()
{
    stdio_init_all();

    BUZZER Buzzer(BUZZER_PIN);
    Buzzer.init();

    constexpr uint32_t melody[] = {523, 587, 659, 698, 783};
    while (true) 
    {
        for (uint32_t freq : melody)
        {
            Buzzer.play_note(freq);
            //play_note(BUZZER_PIN, slice_num, freq);
            sleep_ms(300);
        }
        //play_note(BUZZER_PIN, slice_num, 0);
        Buzzer.play_note(0);
        sleep_ms(1000);
    }
}
