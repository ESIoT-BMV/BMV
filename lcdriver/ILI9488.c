#include "ILI9488.h"
#include "HAL_MSP432_ILI9488.h"

void ILI9488_Init(void) {
    HAL_LCD_PortInit();
    HAL_LCD_SpiInit();

    GPIO_setOutputLowOnPin(LCD_RST_PORT, LCD_RST_PIN);
    HAL_LCD_delay(50);
    GPIO_setOutputHighOnPin(LCD_RST_PORT, LCD_RST_PIN);
    HAL_LCD_delay(120);

    HAL_LCD_writeCommand(CMD_SLPOUT);
    HAL_LCD_delay(120);

    HAL_LCD_writeCommand(CMD_PIXFMT); // set RGB666
    HAL_LCD_writeData(0x66);

    HAL_LCD_writeCommand(CMD_MADCTL); // set horizonal mode + BGR color mode
    HAL_LCD_writeData(LCD_ORIENTATION_UP | CMD_MADCTL_BGR);

    ILI9488_SetDrawFrame(0, 0, LCD_WIDTH, LCD_HEIGHT);
    HAL_LCD_writeCommand(CMD_RAMWR);
    uint32_t i;
    for (i = 0; i < 153600; i++) {
        ILI9488_WritePixelRGB666(0x00, 0x00, 0x00);
    }

    HAL_LCD_writeCommand(CMD_DISPON);
    HAL_LCD_delay(20);
}

void ILI9488_SetDrawFrame(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1) {
    HAL_LCD_writeCommand(CMD_CASET);
    HAL_LCD_writeData((uint8_t)(x0 >> 8));
    HAL_LCD_writeData((uint8_t)(x0));
    HAL_LCD_writeData((uint8_t)(x1 >> 8));
    HAL_LCD_writeData((uint8_t)(x1));

    HAL_LCD_writeCommand(CMD_PASET);
    HAL_LCD_writeData((uint8_t)(y0 >> 8));
    HAL_LCD_writeData((uint8_t)(y0));
    HAL_LCD_writeData((uint8_t)(y1 >> 8));
    HAL_LCD_writeData((uint8_t)(y1));
}

void ILI9488_WritePixelRGB666(uint8_t r, uint8_t g, uint8_t b) {
    HAL_LCD_writeData(r);
    HAL_LCD_writeData(g);
    HAL_LCD_writeData(b);
}

void ILI9488_FillRect(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint8_t r, uint8_t g, uint8_t b) {
    uint32_t totalPixels = (uint32_t)(x1 - x0 + 1) * (uint32_t)(y1 - y0 + 1);
    ILI9488_SetDrawFrame(x0, y0, x1, y1);
    HAL_LCD_writeCommand(CMD_RAMWR); // start drawing pixels
    uint32_t i = 0;
    for (i = 0; i < totalPixels; i++) {
        ILI9488_WritePixelRGB666(r, g, b);
    }
}

void ILI9488_SetOrientation(uint8_t orientation) {
    HAL_LCD_writeCommand(CMD_MADCTL);
    switch (orientation) {
    case LCD_ORIENTATION_UP:
        HAL_LCD_writeData(LCD_ORIENTATION_UP | CMD_MADCTL_BGR);
        break;

    case LCD_ORIENTATION_DOWN:
        HAL_LCD_writeData(LCD_ORIENTATION_DOWN | CMD_MADCTL_BGR);
        break;

    default:
        break;
    }
}
