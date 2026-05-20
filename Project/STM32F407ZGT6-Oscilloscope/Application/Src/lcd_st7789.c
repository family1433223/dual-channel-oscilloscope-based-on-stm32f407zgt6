#include "lcd_st7789.h"

#include <stdlib.h>

extern SPI_HandleTypeDef hspi2;

#define LCD_CS_LOW()   HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_RESET)
#define LCD_CS_HIGH()  HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_SET)
#define LCD_DC_LOW()   HAL_GPIO_WritePin(LCD_DC_PORT, LCD_DC_PIN, GPIO_PIN_RESET)
#define LCD_DC_HIGH()  HAL_GPIO_WritePin(LCD_DC_PORT, LCD_DC_PIN, GPIO_PIN_SET)
#define LCD_RST_LOW()  HAL_GPIO_WritePin(LCD_RST_PORT, LCD_RST_PIN, GPIO_PIN_RESET)
#define LCD_RST_HIGH() HAL_GPIO_WritePin(LCD_RST_PORT, LCD_RST_PIN, GPIO_PIN_SET)

static void LCD_SendCommand(uint8_t cmd);
static void LCD_SendData(const uint8_t *data, uint16_t size);
static void LCD_SetWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
static void LCD_WriteColor(uint16_t color, uint32_t count);
static void LCD_ClearRegion(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color);

static void LCD_SendCommand(uint8_t cmd)
{
    LCD_DC_LOW();
    LCD_CS_LOW();
    HAL_SPI_Transmit(&hspi2, &cmd, 1U, HAL_MAX_DELAY);
    LCD_CS_HIGH();
}

static void LCD_SendData(const uint8_t *data, uint16_t size)
{
    LCD_DC_HIGH();
    LCD_CS_LOW();
    HAL_SPI_Transmit(&hspi2, (uint8_t *)data, size, HAL_MAX_DELAY);
    LCD_CS_HIGH();
}

static void LCD_SetWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    uint8_t data[4];

    LCD_SendCommand(ST7789_CASET);
    data[0] = (uint8_t)(x0 >> 8);
    data[1] = (uint8_t)x0;
    data[2] = (uint8_t)(x1 >> 8);
    data[3] = (uint8_t)x1;
    LCD_SendData(data, 4U);

    LCD_SendCommand(ST7789_RASET);
    data[0] = (uint8_t)(y0 >> 8);
    data[1] = (uint8_t)y0;
    data[2] = (uint8_t)(y1 >> 8);
    data[3] = (uint8_t)y1;
    LCD_SendData(data, 4U);

    LCD_SendCommand(ST7789_RAMWR);
}

static void LCD_WriteColor(uint16_t color, uint32_t count)
{
    uint8_t pixel[2];
    uint32_t i;

    pixel[0] = (uint8_t)(color >> 8);
    pixel[1] = (uint8_t)color;

    LCD_DC_HIGH();
    LCD_CS_LOW();
    for (i = 0; i < count; ++i) {
        HAL_SPI_Transmit(&hspi2, pixel, 2U, HAL_MAX_DELAY);
    }
    LCD_CS_HIGH();
}

static void LCD_ClearRegion(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color)
{
    uint32_t pixels;

    if ((x0 > x1) || (y0 > y1)) {
        return;
    }

    LCD_SetWindow(x0, y0, x1, y1);
    pixels = ((uint32_t)(x1 - x0 + 1U)) * ((uint32_t)(y1 - y0 + 1U));
    LCD_WriteColor(color, pixels);
}

void LCD_Init(void)
{
    static const uint8_t madctl = 0x00U;
    static const uint8_t colmod = 0x55U;
    static const uint8_t gctrl = 0x35U;
    static const uint8_t vcoms = 0x19U;
    static const uint8_t lcmctrl = 0x2CU;
    static const uint8_t vdvvrhen = 0x01U;
    static const uint8_t vrhs = 0x12U;
    static const uint8_t vdvs = 0x20U;
    static const uint8_t frctrl2 = 0x0FU;
    static const uint8_t pwctrl1[2] = {0xA4U, 0xA1U};
    static const uint8_t pvgamctrl[14] = {
        0xD0U, 0x04U, 0x0DU, 0x11U, 0x13U, 0x2BU, 0x3FU,
        0x54U, 0x4CU, 0x18U, 0x0DU, 0x0BU, 0x1FU, 0x23U
    };
    static const uint8_t nvgamctrl[14] = {
        0xD0U, 0x04U, 0x0CU, 0x11U, 0x13U, 0x2CU, 0x3FU,
        0x44U, 0x51U, 0x2FU, 0x1FU, 0x1FU, 0x20U, 0x23U
    };

    LCD_RST_LOW();
    HAL_Delay(20U);
    LCD_RST_HIGH();
    HAL_Delay(120U);

    LCD_SendCommand(ST7789_SWRESET);
    HAL_Delay(150U);
    LCD_SendCommand(ST7789_SLPOUT);
    HAL_Delay(120U);

    LCD_SendCommand(ST7789_MADCTL);
    LCD_SendData(&madctl, 1U);
    LCD_SendCommand(ST7789_COLMOD);
    LCD_SendData(&colmod, 1U);
    LCD_SendCommand(ST7789_GCTRL);
    LCD_SendData(&gctrl, 1U);
    LCD_SendCommand(ST7789_VCOMS);
    LCD_SendData(&vcoms, 1U);
    LCD_SendCommand(ST7789_LCMCTRL);
    LCD_SendData(&lcmctrl, 1U);
    LCD_SendCommand(ST7789_VDVVRHEN);
    LCD_SendData(&vdvvrhen, 1U);
    LCD_SendCommand(ST7789_VRHS);
    LCD_SendData(&vrhs, 1U);
    LCD_SendCommand(ST7789_VDVS);
    LCD_SendData(&vdvs, 1U);
    LCD_SendCommand(ST7789_FRCTRL2);
    LCD_SendData(&frctrl2, 1U);
    LCD_SendCommand(ST7789_PWCTRL1);
    LCD_SendData(pwctrl1, 2U);
    LCD_SendCommand(ST7789_PVGAMCTRL);
    LCD_SendData(pvgamctrl, 14U);
    LCD_SendCommand(ST7789_NVGAMCTRL);
    LCD_SendData(nvgamctrl, 14U);
    LCD_SendCommand(ST7789_INVON);
    LCD_SendCommand(ST7789_NORON);
    HAL_Delay(10U);
    LCD_SendCommand(ST7789_DISPON);
    HAL_Delay(100U);
}

void LCD_Clear(uint16_t color)
{
    LCD_ClearRegion(0U, 0U, LCD_WIDTH - 1U, LCD_HEIGHT - 1U, color);
}

void LCD_DrawPixel(uint16_t x, uint16_t y, uint16_t color)
{
    uint8_t pixel[2];

    if ((x >= LCD_WIDTH) || (y >= LCD_HEIGHT)) {
        return;
    }

    pixel[0] = (uint8_t)(color >> 8);
    pixel[1] = (uint8_t)color;

    LCD_SetWindow(x, y, x, y);
    LCD_SendData(pixel, 2U);
}

void LCD_DrawLine(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color)
{
    int16_t dx;
    int16_t dy;
    int16_t sx;
    int16_t sy;
    int16_t err;
    int16_t e2;

    dx = (int16_t)abs((int)x1 - (int)x0);
    dy = (int16_t)abs((int)y1 - (int)y0);
    sx = (x0 < x1) ? 1 : -1;
    sy = (y0 < y1) ? 1 : -1;
    err = dx - dy;

    while (1) {
        LCD_DrawPixel(x0, y0, color);
        if ((x0 == x1) && (y0 == y1)) {
            break;
        }
        e2 = (int16_t)(err * 2);
        if (e2 > -dy) {
            err -= dy;
            x0 = (uint16_t)((int)x0 + sx);
        }
        if (e2 < dx) {
            err += dx;
            y0 = (uint16_t)((int)y0 + sy);
        }
    }
}

void LCD_DrawWaveform(uint16_t *data, uint16_t length, uint16_t color, uint16_t offset_y)
{
    uint16_t plot_height;
    uint16_t top_y;
    uint16_t bottom_y;
    uint16_t prev_x;
    uint16_t prev_y;
    uint16_t i;

    if (length < 2U) {
        return;
    }

    plot_height = (LCD_HEIGHT / 2U) - 24U;
    top_y = offset_y + 12U;
    bottom_y = top_y + plot_height;

    LCD_ClearRegion(1U, top_y + 1U, LCD_WIDTH - 2U, bottom_y - 1U, BLACK);

    prev_x = 0U;
    prev_y = bottom_y - (uint16_t)(((uint32_t)data[0] * plot_height) / 4095U);

    for (i = 1U; i < length; ++i) {
        uint16_t x;
        uint16_t y;

        x = (uint16_t)(((uint32_t)i * (LCD_WIDTH - 1U)) / (length - 1U));
        y = bottom_y - (uint16_t)(((uint32_t)data[i] * plot_height) / 4095U);
        LCD_DrawLine(prev_x, prev_y, x, y, color);
        prev_x = x;
        prev_y = y;
    }
}

void LCD_DrawGrid(void)
{
    uint16_t i;
    uint16_t half_height;

    half_height = LCD_HEIGHT / 2U;

    LCD_Clear(BLACK);

    for (i = 0U; i < LCD_HEIGHT; i += 20U) {
        LCD_DrawLine(0U, i, LCD_WIDTH - 1U, i, GRID_COLOR);
    }

    for (i = 0U; i < LCD_WIDTH; i += 20U) {
        LCD_DrawLine(i, 0U, i, LCD_HEIGHT - 1U, GRID_COLOR);
    }

    LCD_DrawLine(0U, half_height, LCD_WIDTH - 1U, half_height, WHITE);
}

void LCD_PrintString(uint16_t x, uint16_t y, const char *str, uint16_t color)
{
    (void)x;
    (void)y;
    (void)str;
    (void)color;
}
