#include "ssd1306.hpp"
#include "pico/stdlib.h" // Solo para sleep_ms()
#include "ssd1306_text.hpp"

// NO se repiten los valores por defecto (= 128, = 32)
SSD1306::SSD1306(i2c_inst_t* i2c, uint8_t addr, uint8_t width, uint8_t height)
    : i2c_(i2c), addr_(addr), width_(width), height_(height) {

        if (width_ == 0 || width_ > MAX_WIDTH)
        {
            width_ = MAX_WIDTH;
        }
        if (height_ != 32 && height_ != 64)
        {
            height_ = 32;
        }

        pages_          = height_ / 8;
        total_bytes_    = static_cast<size_t>(width_)* pages_;

        buffer_[0] = static_cast<uint8_t>(Control::Draw);
        for (size_t i = 1; i <= total_bytes_; i++)
        {
            buffer_[i] = 0x00;
        }
    }

void SSD1306::init() 
{
    sleep_ms(100);

    uint8_t mux_ratio = static_cast<uint8_t>(height_ - 1);
    uint8_t com_pins  = (height_ == 64) ? 0x12 : 0x02;

    const uint8_t init_cmds[] = {
        static_cast<uint8_t>(Cmd::SetDisplayOff),
        static_cast<uint8_t>(Cmd::SetMuxRatio),         mux_ratio,
        static_cast<uint8_t>(Cmd::SetDisplayOffset),    0x00,
        static_cast<uint8_t>(Cmd::SetDisplayStartLine),
        static_cast<uint8_t>(Cmd::SetSegRemap),
        static_cast<uint8_t>(Cmd::SetComScanDec),
        static_cast<uint8_t>(Cmd::SetComPinsCfg),       com_pins,
        static_cast<uint8_t>(Cmd::SetContrast),         0x7F,
        static_cast<uint8_t>(Cmd::SetEntireOn),
        static_cast<uint8_t>(Cmd::SetNormalDisplay),
        static_cast<uint8_t>(Cmd::SetDisplayClockDiv),  0x80,
        static_cast<uint8_t>(Cmd::SetPrecharge),        0x22,
        static_cast<uint8_t>(Cmd::SetVcomDeselect),     0x20,
        static_cast<uint8_t>(Cmd::SetMemoryMode),       0x00,
        static_cast<uint8_t>(Cmd::SetScroll),
        static_cast<uint8_t>(Cmd::SetChargePump),       0x14,
    };

    send_cmd(init_cmds, sizeof(init_cmds));
    clear();

    const uint8_t on = static_cast<uint8_t>(Cmd::SetDisplayOn);
    send_cmd(&on, 1);
    sleep_ms(100);
}

void SSD1306::send_cmd(const uint8_t* cmds, size_t len) 
{
    if (len == 0 || len > 31) 
    {
        return;
    }
    uint8_t buf[32];
    buf[0] = static_cast<uint8_t>(Control::Cmd);
    for (size_t i = 0; i < len; i++) 
    {
        buf[i + 1] = cmds[i];
    }
    i2c_write_blocking(i2c_, addr_, buf, len + 1, false);
}

void SSD1306::draw() 
{
    const uint8_t rango[] = {
        static_cast<uint8_t>(Cmd::SetColAddr),  0, static_cast<uint8_t>(width_ - 1),
        static_cast<uint8_t>(Cmd::SetPageAddr), 0, static_cast<uint8_t>(pages_ - 1)
    };
    send_cmd(rango, sizeof(rango));
    i2c_write_blocking(i2c_, addr_, buffer_, total_bytes_ + 1, false);
}

void SSD1306::clear() 
{
    buffer_[0] = static_cast<uint8_t>(Control::Draw);
    for (size_t i = 1; i <= total_bytes_; i++) 
    {
        buffer_[i] = 0x00;
    }
    draw();
}

void SSD1306::set_pixel(int x, int y, bool on) 
{
    if (x < 0 || x >= width_ || y < 0 || y >= height_) 
    {
        return;
    }
    int page  = y / 8;
    int index = x + (page * width_);
    int bit   = y % 8;
    uint8_t mask = static_cast<uint8_t>(1 << bit);

    //buffer_[index + 1] |= static_cast<uint8_t>(1 << bit);

    if (on)
    {
        buffer_[index + 1] |= mask;
    }
    else
    {
        buffer_[index + 1] &= ~mask;
    }
    
}

int SSD1306::get_text_index(uint8_t ch)
{
    if (ch >= 'A' && ch <= 'Z')
    {
        return (ch - 'A' + 1);
    }
    else if (ch >= '0' && ch <= '9')
    {
        return (ch - '0' + 27);
    }
    else
    {
        return 0; // Carácter no definido -> espacio
    }
}

void SSD1306::write_char(int16_t x, int16_t y, uint8_t ch)
{
    if (x < 0 || x >= width_ || y < 0 || y >= height_)
    {
        return;
    }

    int page   = y / 8;
    int idx    = get_text_index(ch);
    int fb_idx = (page * width_) + x + 1;

    for (int i = 0; i < 8; i++)
    {
        if (x + i >= width_)
        {
            break;
        }
        buffer_[fb_idx + i] = text[idx * 8 + i];
    }
}

void SSD1306::write_string(int16_t x, int16_t y, const char* str)
{
    if (str == nullptr || x < 0 || x >= width_ || y < 0 || y >= height_)
    {
        return;
    }

    while (*str != '\0' && x < width_)
    {
        write_char(x, y, static_cast<uint8_t>(*str++));
        x += 8;
    }
}