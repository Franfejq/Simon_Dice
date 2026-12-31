add_library(LED STATIC
    led.hpp
    led.cpp
)

target_include_directories(LED PUBLIC
    ${CMAKE_CURRENT_LIST_DIR})

target_link_libraries(LED
    PUBLIC
            hardware_pwm
    PRIVATE
            pico_stdlib)