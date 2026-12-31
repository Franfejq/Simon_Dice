add_subdirectory(SSD1306)
add_subdirectory(BUZZER)
add_subdirectory(LED)
add_subdirectory(MECHANICAL_BUTTON)

add_library(frn_sdk INTERFACE)

target_link_libraries(frn_sdk INTERFACE
    SSD1306
    BUZZER
    LED
    MECHANICAL_BUTTON)
