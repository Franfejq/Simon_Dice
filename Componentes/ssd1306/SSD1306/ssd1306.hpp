#pragma once 

#include <cstddef>
#include <cstdint>
#include "hardware/i2c.h"

class SSD1306 {
public:
    //Los valores por defecto ( = 128, = 32) van UNICAMENTE aqui en el .hpp
    SSD1306(i2c_inst_t* i2c, uint8_t addr, uint8_t width = 128, uint8_t height = 32);

    void init();
    void send_cmd(const uint8_t* cmds, size_t len);
    void draw();
    void clear();
    void set_pixel(int x, int y, bool on);

private:
    static constexpr uint8_t MAX_WIDTH = 128;
    static constexpr uint8_t MAX_HEIGHT = 64;
    static constexpr size_t  MAX_BUFFER = MAX_WIDTH * (MAX_HEIGHT / 8); //1024 Bytes
    
    enum class Control : uint8_t 
    {
        Cmd = 0x00,
        Draw = 0x40
    };

    enum class Cmd : uint8_t 
    {
        DisplayOff         = 0xAE,
        DisplayOn          = 0xAF,
        SetMuxRatio        = 0xA8,
        SetDisplayOffset   = 0xD3,
        SetStartLine       = 0x40,
        SetSegRemap        = 0xA1,
        SetComScanDec      = 0xC8,
        SetComPins         = 0xDA,
        SetContrast        = 0x81,
        DisplayAllOnResume = 0xA4,
        NormalDisplay      = 0xA6,
        SetClockDiv        = 0xD5,
        SetPrecharge       = 0xD9,
        SetVcomDeselect    = 0xDB,
        SetMemoryMode      = 0x20,
        SetColAddr         = 0x21,
        SetPageAddr        = 0x22,
        DeactivateScroll   = 0x2E,
        ChargePump         = 0x8D,
    };

    i2c_inst_t* i2c_;
    uint8_t     addr_;
    uint8_t     width_;
    uint8_t     height_;
    uint8_t     pages_;
    size_t      total_bytes_;
    uint8_t     buffer_[MAX_BUFFER + 1];

};