// ESP Boy - minimal TFT_eSPI setup for a 1.8" 128x160 ST7735S module on ESP32.
// Replace the whole contents of  <Arduino>/libraries/TFT_eSPI/User_Setup.h  with this file.

#define USER_SETUP_INFO "ESP Boy"

#define ST7735_DRIVER
#define TFT_WIDTH  128
#define TFT_HEIGHT 160

// Display variant. If the picture is shifted or a coloured line shows at an edge,
// replace BLACKTAB with ST7735_GREENTAB2 or ST7735_REDTAB.
#define ST7735_BLACKTAB

// Wrong colours (red <-> blue)?   uncomment:  #define TFT_RGB_ORDER TFT_BGR
// Inverted colours?               uncomment:  #define TFT_INVERSION_ON

// SPI pins. MISO is not used by the display, but it must be defined (GPIO 19)
// so the SD card, which shares the bus, can still read after tft.init().
#define TFT_MISO 19
#define TFT_MOSI 23   // module pin "SDA"
#define TFT_SCLK 18   // module pin "SCL"
#define TFT_CS    5
#define TFT_DC   21
#define TFT_RST  22

#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_FONT6
#define LOAD_FONT7
#define LOAD_FONT8
#define LOAD_GFXFF
#define SMOOTH_FONT

// 20 MHz is safe on a breadboard. Try 27000000 or 40000000 with short wires.
#define SPI_FREQUENCY 20000000
