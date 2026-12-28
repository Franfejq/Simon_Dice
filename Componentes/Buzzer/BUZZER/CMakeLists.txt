add_library(BUZZER STATIC
  buzzer.hpp
  buzzer.cpp
)

target_include_directories(BUZZER PUBLIC
  ${CMAKE_CURRENT_LIST_DIR})

target_link_libraries(BUZZER
    PUBLIC
            hardware_pwm
    PRIVATE
            pico_stdlib)
