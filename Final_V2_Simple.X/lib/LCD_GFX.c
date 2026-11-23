#include "LCD_GFX.h"
#include "ST7735.h"
#include <stdlib.h>
#include <math.h>

uint16_t rgb565(uint8_t red, uint8_t green, uint8_t blue)
{
	return ((((31*(red+4))/255)<<11) | (((63*(green+2))/255)<<5) | ((31*(blue+4))/255));
}

void LCD_drawPixel(uint8_t x, uint8_t y, uint16_t color) {
	LCD_setAddr(x,y,x,y);
	SPI_ControllerTx_16bit(color);
}

void LCD_drawChar(uint8_t x, uint8_t y, uint16_t character, uint16_t fColor, uint16_t bColor){
	uint16_t row = character - 0x20;
	if ((LCD_WIDTH-x>7)&&(LCD_HEIGHT-y>7)){
		LCD_setAddr(x, y, x + 4, y + 7);  // changed: one 5x8 window per character
		clear(LCD_PORT, LCD_TFT_CS);
		for (uint8_t j = 0; j < 8; j++) {
			for (uint8_t i = 0; i < 5; i++) {
				uint8_t pixels = pgm_read_byte(&ASCII[row][i]);
				SPI_ControllerTx_16bit_stream(((pixels >> j) & 1) ? fColor : bColor);
			}
		}
		set(LCD_PORT, LCD_TFT_CS);
	}
}

void LCD_drawCharScaled(uint8_t x, uint8_t y, char character, uint16_t fColor, uint16_t bColor, uint8_t scale)
{
	uint8_t row = (uint8_t)character - 0x20;
	if (x + 5 * scale > LCD_WIDTH || y + 8 * scale > LCD_HEIGHT) {
		return;
	}
	LCD_setAddr(x, y, x + 5 * scale - 1, y + 8 * scale - 1);
	clear(LCD_PORT, LCD_TFT_CS);
	for (uint8_t j = 0; j < 8; j++) {
		for (uint8_t sy = 0; sy < scale; sy++) {
			for (uint8_t i = 0; i < 5; i++) {
				uint16_t c = ((pgm_read_byte(&ASCII[row][i]) >> j) & 1) ? fColor : bColor;
				for (uint8_t sx = 0; sx < scale; sx++) {
					SPI_ControllerTx_16bit_stream(c);
				}
			}
		}
	}
	set(LCD_PORT, LCD_TFT_CS);
}

void LCD_drawStringScaled(uint8_t x, uint8_t y, const char* str, uint16_t fg, uint16_t bg, uint8_t scale)
{
	while (*str != '\0' && x + 5 * scale <= LCD_WIDTH) {
		LCD_drawCharScaled(x, y, *str, fg, bg, scale);
		x += 6 * scale;
		str++;
	}
}

void LCD_drawVLine(uint8_t x, uint8_t y0, uint8_t y1, uint16_t color)
{
	if (y0 > y1) {
		uint8_t t = y0;
		y0 = y1;
		y1 = t;
	}
	LCD_drawBlock(x, y0, x, y1, color);
}

void LCD_drawCircle(uint8_t x0, uint8_t y0, uint8_t radius,uint16_t color)
{
    short upY = y0 - radius;
    short downY = y0 + radius;

    for (short y = upY; y <= downY; y++) {
        if (y < 0 || y > 127) {
            continue;
        } else {
            long dy = (long)y - y0;
            long r = radius;

            short length = (short)sqrt((double)(r * r - dy * dy));

            short leftX = x0 - length;
            short rightX = x0 + length;

            uint8_t validLeftX;
            uint8_t validRightX;

            if ((leftX < 0 && rightX < 0) || (leftX > 159 && rightX > 159)) {
                continue;
            } else if (leftX <0 && rightX > 159) {
                validLeftX = 0;
                validRightX = 159;
            } else if (leftX < 0) {
                validLeftX = 0;
                validRightX = rightX;
            } else if (rightX > 159) {
                validLeftX = leftX;
                validRightX = 159;
            } else if (leftX >= 0 && rightX <= 159){
                validLeftX = leftX;
                validRightX = rightX;
            } else {
                continue;
            }

            LCD_setAddr(validLeftX, y, validRightX, y);

            clear(LCD_PORT, LCD_TFT_CS);

            for (uint16_t i = (validRightX - validLeftX + 1); i > 0; i--) {
               SPI_ControllerTx_16bit_stream(color);
            }

            set(LCD_PORT, LCD_TFT_CS);
        }
    }
}

void LCD_drawLine(short x0,short y0,short x1,short y1,uint16_t c)
{
    short dx = abs(x1 - x0);
    short dy = abs(y1 - y0);

    short sx = (x0 < x1) ? 1 : -1;
    short sy = (y0 < y1) ? 1 : -1;

    short x = x0;
    short y = y0;
    short err;

    if (dx >= dy) {
        err = 2 * dy - dx;
        for (short i = 0; i <= dx; i++) {
            LCD_drawPixel(x, y, c);

            if (err >= 0) {
                y += sy;
                err -= 2 * dx;
            }

            err += 2 * dy;
            x += sx;
        }
    }
    else {
        err = 2 * dx - dy;

        for (short i = 0; i <= dy; i++) {
            LCD_drawPixel(x, y, c);

            if (err >= 0) {
                x += sx;
                err -= 2 * dy;
            }

            err += 2 * dx;
            y += sy;
        }
    }
}

void LCD_drawBlock(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1,uint16_t color)
{
    LCD_setAddr(x0,y0,x1,y1);

    clear(LCD_PORT, LCD_TFT_CS);

    for (uint16_t i = (x1 - x0 + 1) * (y1 - y0 + 1); i > 0; i--) {
       SPI_ControllerTx_16bit_stream(color);
    }

    set(LCD_PORT, LCD_TFT_CS);
}

void LCD_setScreen(uint16_t color)
{
    LCD_setAddr(0,0,159,127);

    clear(LCD_PORT, LCD_TFT_CS);

    for (uint16_t i = 20480; i > 0; i--) {
       SPI_ControllerTx_16bit_stream(color);
    }

    set(LCD_PORT, LCD_TFT_CS);
}

void LCD_drawString(uint8_t x, uint8_t y, char* str, uint16_t fg, uint16_t bg)
{
    short currentX = x;

    while (*str != '\0' && currentX + 7 < 160) {
        LCD_drawChar(currentX, y, *str, fg, bg);
        currentX += 6;
        str++;
    }
}

void LCD_beginRegion(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1) {
    LCD_setAddr(x0, y0, x1, y1);
    clear(LCD_PORT, LCD_TFT_CS);
}

void LCD_writeRegionColor(uint16_t color) {
    SPI_ControllerTx_16bit_stream(color);
}

void LCD_endRegion(void) {
    set(LCD_PORT, LCD_TFT_CS);
}
