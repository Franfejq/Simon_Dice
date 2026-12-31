add_library(SSD1306 STATIC 
	ssd1306.hpp
	ssd1306_text.hpp
	ssd1306.cpp)

target_include_directories(SSD1306 PUBLIC 
	${CMAKE_CURRENT_LIST_DIR})

target_link_libraries(SSD1306 
	PUBLIC 
		hardware_i2c
	PRIVATE
		pico_stdlib
	)