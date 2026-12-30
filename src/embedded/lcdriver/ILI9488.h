#ifndef __ILI9488_H_
#define __ILI9488_H_

#include <stdint.h>
#include <ti/devices/msp432p4xx/driverlib/driverlib.h>

// LCD Screen Dimensions
#define LCD_VERTICAL_MAX 320
#define LCD_HEIGHT (LCD_VERTICAL_MAX - 1)
#define LCD_HORIZONTAL_MAX 480
#define LCD_WIDTH (LCD_HORIZONTAL_MAX - 1)

// ILI9488 LCD controller Command Set
#define CMD_SWRESET 0x01
#define CMD_SLPOUT 0x11
#define CMD_DISPON 0x29
#define CMD_CASET 0x2A
#define CMD_PASET 0x2B
#define CMD_RAMWR 0x2C
#define CMD_MADCTL 0x36
#define CMD_PIXFMT 0x3A
#define CMD_MADCTL_BGR 0x08

// LCD Orientations
#define LCD_ORIENTATION_UP 0x20   // pins to the right
#define LCD_ORIENTATION_DOWN 0xE0 // pins to the left

void ILI9488_Init(void);

void ILI9488_SetDrawFrame(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);

void ILI9488_WritePixelRGB666(uint8_t r, uint8_t g, uint8_t b, uint32_t count);

void ILI9488_FillRect(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint8_t r, uint8_t g, uint8_t b);

void ILI9488_SetOrientation(uint8_t orientation);

#endif /* __ILI9488_H_ */
