#ifndef __LCD_ST7789_H
#define __LCD_ST7789_H

#include "main.h"

#define ST7789_SWRESET           0x01U
#define ST7789_SLPOUT            0x11U
#define ST7789_NORON             0x13U
#define ST7789_INVOFF            0x20U
#define ST7789_INVON             0x21U
#define ST7789_DISPON            0x29U
#define ST7789_CASET             0x2AU
#define ST7789_RASET             0x2BU
#define ST7789_RAMWR             0x2CU
#define ST7789_MADCTL            0x36U
#define ST7789_COLMOD            0x3AU
#define ST7789_GCTRL             0xB7U
#define ST7789_VCOMS             0xBBU
#define ST7789_LCMCTRL           0xC0U
#define ST7789_VDVVRHEN          0xC2U
#define ST7789_VRHS              0xC3U
#define ST7789_VDVS              0xC4U
#define ST7789_FRCTRL2           0xC6U
#define ST7789_PWCTRL1           0xD0U
#define ST7789_PVGAMCTRL         0xE0U
#define ST7789_NVGAMCTRL         0xE1U

#define BLACK                    0x0000U
#define BLUE                     0x001FU
#define RED                      0xF800U
#define GREEN                    0x07E0U
#define CYAN                     0x07FFU
#define MAGENTA                  0xF81FU
#define YELLOW                   0xFFE0U
#define WHITE                    0xFFFFU

#define LCD_CS_PIN               GPIO_PIN_12
#define LCD_CS_PORT              GPIOB
#define LCD_DC_PIN               GPIO_PIN_0
#define LCD_DC_PORT              GPIOC
#define LCD_RST_PIN              GPIO_PIN_1
#define LCD_RST_PORT             GPIOC
#define LCD_BL_PIN               GPIO_PIN_2
#define LCD_BL_PORT              GPIOC

void LCD_Init(void);
void LCD_Clear(uint16_t color);
void LCD_DrawGrid(void);
void LCD_DrawPixel(uint16_t x, uint16_t y, uint16_t color);
void LCD_DrawLine(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color);
void LCD_DrawWaveform(uint16_t *data, uint16_t length, uint16_t color, uint16_t offset_y);
void LCD_PrintString(uint16_t x, uint16_t y, const char *str, uint16_t color);

#endif
