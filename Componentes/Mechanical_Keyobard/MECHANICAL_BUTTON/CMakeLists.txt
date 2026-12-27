add_library(MECHANICAL_BUTTON STATIC
    mechanical_keyboard.hpp
    mechanical_keyboard.cpp
    )

target_include_directories(MECHANICAL_BUTTON PUBLIC
    ${CMAKE_CURRENT_LIST_DIR})

target_link_libraries(MECHANICAL_BUTTON
    PUBLIC
            hardware_gpio
    PRIVATE
            pico_stdlib)