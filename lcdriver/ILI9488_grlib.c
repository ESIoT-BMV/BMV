#include "ILI9488_grlib.h"
#include "HAL_MSP432_ILI9488.h"
#include "ILI9488.h"

static inline void DrawPixel_RGB666(uint16_t color, uint32_t count) {
    uint8_t r = ((color >> 8) & 0xf8);
    uint8_t g = ((color >> 3) & 0xfc);
    uint8_t b = ((color << 3) & 0xf8);
    ILI9488_WritePixelRGB666(r, g, b, count);
}

static void ILI9488_PixelDraw(const Graphics_Display *pDisplay, int16_t lX, int16_t lY, uint16_t color) {

    ILI9488_SetDrawFrame(lX, lY, lX, lY);

    //
    // Write the pixel value.
    //
    HAL_LCD_writeCommand(CMD_RAMWR);
    DrawPixel_RGB666(color, 1);
}

static void ILI9488_PixelDrawMultiple(const Graphics_Display *pDisplay, int16_t lX, int16_t lY, int16_t lX0,
                                      int16_t lCount, int16_t lBPP, const uint8_t *pucData,
                                      const uint32_t *pucPalette) {

    uint16_t Data;

    //
    // Set the cursor increment to left to right, followed by top to bottom.
    //
    ILI9488_SetDrawFrame(lX, lY, lX + lCount - 1, lY);
    HAL_LCD_writeCommand(CMD_RAMWR);

    //
    // Determine how to interpret the pixel data based on the number of bits
    // per pixel.
    //
    switch (lBPP) {
    // The pixel data is in 1 bit per pixel format
    case 1: {
        // Loop while there are more pixels to draw
        while (lCount > 0) {
            // Get the next byte of image data
            Data = *pucData++;

            // Loop through the pixels in this byte of image data
            for (; (lX0 < 8) && lCount; lX0++, lCount--) {
                // Draw this pixel in the appropriate color
                DrawPixel_RGB666(((uint16_t)(((uint32_t *)pucPalette)[(Data >> (7 - lX0)) & 1])), 1);
            }

            // Start at the beginning of the next byte of image data
            lX0 = 0;
        }
        // The image data has been drawn

        break;
    }

    // The pixel data is in 4 bit per pixel format
    case 4: {
        // Loop while there are more pixels to draw.  "Duff's device" is
        // used to jump into the middle of the loop if the first nibble of
        // the pixel data should not be used.  Duff's device makes use of
        // the fact that a case statement is legal anywhere within a
        // sub-block of a switch statement.  See
        // http://en.wikipedia.org/wiki/Duff's_device for detailed
        // information about Duff's device.
        switch (lX0 & 1) {
        case 0:

            while (lCount) {
                // Get the upper nibble of the next byte of pixel data
                // and extract the corresponding entry from the palette
                Data = (*pucData >> 4);
                Data = (*(uint16_t *)(pucPalette + Data));
                // Write to LCD screen
                DrawPixel_RGB666(Data, 1);

                // Decrement the count of pixels to draw
                lCount--;

                // See if there is another pixel to draw
                if (lCount) {
                case 1: // DUFF cheat
                    // Get the lower nibble of the next byte of pixel
                    // data and extract the corresponding entry from
                    // the palette
                    Data = (*pucData++ & 15);
                    Data = (*(uint16_t *)(pucPalette + Data));
                    // Write to LCD screen
                    DrawPixel_RGB666(Data, 1);

                    // Decrement the count of pixels to draw
                    lCount--;
                }
            }
        }
        // The image data has been drawn.

        break;
    }

    // The pixel data is in 8 bit per pixel format
    case 8: {
        // Loop while there are more pixels to draw
        while (lCount--) {
            // Get the next byte of pixel data and extract the
            // corresponding entry from the palette
            Data = *pucData++;
            Data = (*(uint16_t *)(pucPalette + Data));
            // Write to LCD screen
            DrawPixel_RGB666(Data, 1);
        }
        // The image data has been drawn
        break;
    }

    //
    // We are being passed data in the display's native format.  Merely
    // write it directly to the display.  This is a special case which is
    // not used by the graphics library but which is helpful to
    // applications which may want to handle, for example, JPEG images.
    //
    case 16: {
        uint16_t usData;

        // Loop while there are more pixels to draw.

        while (lCount--) {
            // Get the next byte of pixel data and extract the
            // corresponding entry from the palette
            usData = *((uint16_t *)pucData);
            pucData += 2;

            // Translate this palette entry and write it to the screen
            DrawPixel_RGB666(usData, 1);
        }
    }
    }
}

static void ILI9488_LineDrawH(const Graphics_Display *pDisplay, int16_t lX1, int16_t lX2, int16_t lY, uint16_t color) {

    ILI9488_SetDrawFrame(lX1, lY, lX2, lY);

    //
    // Write the pixel value.
    //
    int16_t i;
    HAL_LCD_writeCommand(CMD_RAMWR);
    DrawPixel_RGB666(color, lX2 - lX1);
}

static void ILI9488_LineDrawV(const Graphics_Display *pDisplay, int16_t lX, int16_t lY1, int16_t lY2, uint16_t color) {

    ILI9488_SetDrawFrame(lX, lY1, lX, lY2);

    //
    // Write the pixel value.
    //
    int16_t i;
    HAL_LCD_writeCommand(CMD_RAMWR);
    DrawPixel_RGB666(color, lY2 - lY1);
}

static void ILI9488_RectFill(const Graphics_Display *pDisplay, const Graphics_Rectangle *pRect, uint16_t color) {
    int16_t x0 = pRect->sXMin;
    int16_t x1 = pRect->sXMax;
    int16_t y0 = pRect->sYMin;
    int16_t y1 = pRect->sYMax;

    ILI9488_SetDrawFrame(x0, y0, x1, y1);

    // uint8_t r = ((color >> 8) & 0xf8);
    // uint8_t g = ((color >> 3) & 0xfc);
    // uint8_t b = ((color << 3) & 0xf8);

    //
    // Write the pixel value.
    //
    // int32_t i;
    int32_t pixels = (x1 - x0 + 1) * (y1 - y0 + 1);
    HAL_LCD_writeCommand(CMD_RAMWR);
    DrawPixel_RGB666(color, pixels);
}

static uint32_t ILI9488_ColorTranslate(const Graphics_Display *pDisplay, uint32_t color) {
    //
    // Translate from a 24-bit RGB color to a 5-6-5 RGB color. because grlib uses 16bit for rappresenting colors
    //

    uint16_t r = ((color) & 0x00f80000) >> 8;
    uint16_t g = ((color) & 0x0000fc00) >> 5;
    uint16_t b = ((color) & 0x000000f8) >> 3;
    return (uint32_t)(r | g | b);
}

static void ILI9488_Flush(const Graphics_Display *pDisplay) { return; }

static void ILI9488_ClearScreen(const Graphics_Display *pDisplay, uint16_t ulValue) {
    Graphics_Rectangle rect = {0, 0, LCD_WIDTH, LCD_HEIGHT};
    ILI9488_RectFill(pDisplay, &rect, ulValue);
}

Graphics_Display g_sILI9488_display = {
    sizeof(Graphics_Display),
    0,
    LCD_HORIZONTAL_MAX,
    LCD_VERTICAL_MAX,
};

const Graphics_Display_Functions g_sILI9488_funcs = {
    ILI9488_PixelDraw, ILI9488_PixelDrawMultiple, ILI9488_LineDrawH,
    ILI9488_LineDrawV, ILI9488_RectFill,          ILI9488_ColorTranslate,
    ILI9488_Flush,     ILI9488_ClearScreen

};
