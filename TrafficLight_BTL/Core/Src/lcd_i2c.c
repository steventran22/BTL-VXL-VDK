#include "lcd_i2c.h"
#include "main.h"

#include <string.h>

#define LCD_I2C_ADDRESS (0x27U << 1)
#define LCD_BACKLIGHT 0x08U
#define LCD_ENABLE    0x04U
#define LCD_REGISTER  0x01U

static I2C_HandleTypeDef *lcd_i2c;

static void lcd_write_byte(uint8_t value)
{
    if (HAL_I2C_Master_Transmit(lcd_i2c, LCD_I2C_ADDRESS, &value, 1U, 100U) != HAL_OK) {
        Error_Handler();
    }
}

static void lcd_write_nibble(uint8_t nibble, uint8_t mode)
{
    uint8_t value = (uint8_t)((nibble & 0xF0U) | LCD_BACKLIGHT | mode);

    lcd_write_byte((uint8_t)(value | LCD_ENABLE));
    lcd_write_byte(value);
}

static void lcd_send(uint8_t value, uint8_t mode)
{
    lcd_write_nibble(value, mode);
    lcd_write_nibble((uint8_t)(value << 4), mode);
}

static void lcd_command(uint8_t command)
{
    lcd_send(command, 0U);
    HAL_Delay(2U);
}

static void lcd_write_line(uint8_t row, const char *text)
{
    char line[16];
    size_t length = text == 0 ? 0U : strlen(text);

    if (length > sizeof(line)) {
        length = sizeof(line);
    }
    memset(line, ' ', sizeof(line));
    if (length > 0U) {
        memcpy(line, text, length);
    }

    lcd_command((uint8_t)(row == 0U ? 0x80U : 0xC0U));
    for (size_t i = 0; i < sizeof(line); i++) {
        lcd_send((uint8_t)line[i], LCD_REGISTER);
    }
}

void LCD_Init(I2C_HandleTypeDef *hi2c)
{
    lcd_i2c = hi2c;
    HAL_Delay(50U);
    lcd_write_nibble(0x30U, 0U);
    HAL_Delay(5U);
    lcd_write_nibble(0x30U, 0U);
    HAL_Delay(1U);
    lcd_write_nibble(0x30U, 0U);
    lcd_write_nibble(0x20U, 0U);
    lcd_command(0x28U);
    lcd_command(0x0CU);
    lcd_command(0x06U);
    lcd_command(0x01U);
}

void LCD_ShowMenu(const char *line1, const char *line2)
{
    lcd_write_line(0U, line1);
    lcd_write_line(1U, line2);
}
