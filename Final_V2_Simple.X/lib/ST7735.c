#include <avr/io.h>
#include <util/delay.h>
#include <avr/pgmspace.h>
#include "ST7735.h"

static void lcd_pin_init(void)
{
	LCD_DDR |= (1<<LCD_DC)|(1<<LCD_RST)|(1<<LCD_TFT_CS)|(1<<LCD_MOSI)|(1<<LCD_SCK);
	LCD_LITE_DDR |= (1<<LCD_LITE);

	TCCR0A |= (1<<COM0A1)|(1<<WGM01)|(1<<WGM00);
	TCCR0B |= (1<<CS02);
	OCR0A = 127;

	_delay_ms(50);
	set(LCD_PORT, LCD_RST);
}

static void SPI_Controller_Init(void)
{
	SPCR0 = (1<<SPE) | (1<<MSTR);
	SPSR0 = (1<<SPI2X);
}

void Delay_ms(unsigned int n)
{
	while (n--)
	{
		_delay_ms(1);
	}
}

void SPI_ControllerTx(uint8_t data)
{
	clear(LCD_PORT, LCD_TFT_CS);

	SPI_ControllerTx_stream(data);

	set(LCD_PORT, LCD_TFT_CS);
}

void SPI_ControllerTx_stream(uint8_t stream)
{
	SPDR0 = stream;
	while(!(SPSR0 & (1<<SPIF)));
}

void SPI_ControllerTx_16bit(uint16_t data)
{
	uint8_t temp = data >> 8;
	clear(LCD_PORT, LCD_TFT_CS);

	SPDR0 = temp;
	while(!(SPSR0 & (1<<SPIF)));
	SPDR0 = data;
	while(!(SPSR0 & (1<<SPIF)));

	set(LCD_PORT, LCD_TFT_CS);
}

void SPI_ControllerTx_16bit_stream(uint16_t data)
{
	uint8_t temp = data >> 8;

	SPDR0 = temp;
	while(!(SPSR0 & (1<<SPIF)));
	SPDR0 = data;
	while(!(SPSR0 & (1<<SPIF)));
}

void lcd_init(void)
{
	lcd_pin_init();
	SPI_Controller_Init();
	_delay_ms(5);

	static uint8_t ST7735_cmds[]  =
	{
		ST7735_SWRESET, 0, 150,
		ST7735_SLPOUT, 0, 255,
		ST7735_FRMCTR1, 3, 0x01, 0x2C, 0x2D, 0,
		ST7735_FRMCTR2, 3, 0x01, 0x2C, 0x2D, 0,
		ST7735_FRMCTR3, 6, 0x01, 0x2C, 0x2D, 0x01, 0x2C, 0x2D, 0,
		ST7735_INVCTR, 1, 0x07, 0,
		ST7735_PWCTR1, 3, 0x0A, 0x02, 0x84, 5,
		ST7735_PWCTR2, 1, 0xC5, 5,
		ST7735_PWCTR3, 2, 0x0A, 0x00, 5,
		ST7735_PWCTR4, 2, 0x8A, 0x2A, 5,
		ST7735_PWCTR5, 2, 0x8A, 0xEE, 5,
		ST7735_VMCTR1, 1, 0x0E, 0,
		ST7735_INVOFF, 0, 0,
		ST7735_MADCTL, 1, 0xC8, 0,
		ST7735_COLMOD, 1, 0x05, 0,
		ST7735_CASET, 4, 0x00, 0x00, 0x00, 0x7F, 0,
		ST7735_RASET, 4, 0x00, 0x00, 0x00, 0x9F, 0,
		ST7735_GMCTRP1, 16, 0x02, 0x1C, 0x07, 0x12, 0x37, 0x32, 0x29, 0x2D,
		0x29, 0x25, 0x2B, 0x39, 0x00, 0x01, 0x03, 0x10, 0,
		ST7735_GMCTRN1, 16, 0x03, 0x1D, 0x07, 0x06, 0x2E, 0x2C, 0x29,0x2D,
		0x2E, 0x2E, 0x37, 0x3F, 0x00, 0x00, 0x02, 0x10, 0,
		ST7735_NORON, 0, 10,
		ST7735_DISPON, 0, 100,
		ST7735_MADCTL, 1, MADCTL_MX | MADCTL_MV | MADCTL_RGB, 10
	};

	sendCommands(ST7735_cmds, 22);
}

void sendCommands (const uint8_t *cmds, uint8_t length)
{
	uint8_t numCommands, numData, waitTime;

	numCommands = length;

	clear(LCD_PORT, LCD_TFT_CS);

	while (numCommands--)
	{
		clear(LCD_PORT, LCD_DC);

		SPI_ControllerTx_stream(*cmds++);

		numData = *cmds++;

		set(LCD_PORT, LCD_DC);
		while (numData--)
		{
			SPI_ControllerTx_stream(*cmds++);

		}

		waitTime = *cmds++;
		if (waitTime!=0)
		{
			Delay_ms((waitTime==255 ? 500 : waitTime));
		}
	}

	set(LCD_PORT, LCD_TFT_CS);
}

void LCD_setAddr(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1)
{
	uint8_t ST7735_cmds[]  =
	{
		ST7735_CASET, 4, 0x00, x0, 0x00, x1, 0,
		ST7735_RASET, 4, 0x00, y0, 0x00, y1, 0,
		ST7735_RAMWR, 0, 0  // changed: no 5 ms delay after RAMWR
	};
	sendCommands(ST7735_cmds, 3);
}

void LCD_brightness(uint8_t intensity)
{
	OCR0A = intensity;
}

void LCD_rotate(uint8_t r)
{
	uint8_t madctl = 0;
	uint8_t rotation = r % 4;

	switch (rotation) {
		case 0:
			madctl = MADCTL_MX | MADCTL_MY | MADCTL_RGB;
			break;
		case 1:
			madctl = MADCTL_MY | MADCTL_MV | MADCTL_RGB;
			break;
		case 2:
			madctl = MADCTL_RGB;
			break;
		case 3:
			madctl = MADCTL_MX | MADCTL_MV | MADCTL_RGB;
			break;
		default:
			madctl = MADCTL_MX | MADCTL_MY | MADCTL_RGB;
			break;
	}

	uint8_t ST7735_cmds[]  =
	{
		ST7735_MADCTL, 1, madctl, 0
	};

	sendCommands(ST7735_cmds, 1);
}
