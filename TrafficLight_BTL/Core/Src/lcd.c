#include "lcd.h"
#include "scheduler.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c1;

/* LCD1602 + PCF8574: P0=RS P1=RW P2=EN P3=BL P4..P7=D4..D7 */
#define LCD_RS 0x01
#define LCD_EN 0x04
#define LCD_BL 0x08

#define LCD_TIMEOUT_MS 5

static uint8_t ready = 0;
static char    buf[LCD_ROWS][LCD_COLS];     /* noi dung can hien thi  */
static char    shown[LCD_ROWS][LCD_COLS];   /* noi dung dang hien thi */
static int     cur_row = -1, cur_col = -1;  /* vi tri con tro hien tai cua LCD (-1: khong ro) */
static uint8_t init_step = 0;

static void lcd_write_nibble(uint8_t nibble) {
    uint8_t hi = (uint8_t)((nibble << 4) & 0xF0) | LCD_BL;
    uint8_t b[2] = { (uint8_t)(hi | LCD_EN), hi };
    HAL_I2C_Master_Transmit(&hi2c1, LCD_I2C_ADDR, b, 2, LCD_TIMEOUT_MS);
}

static void lcd_write_byte(uint8_t value, uint8_t rs) {
    uint8_t hi = (uint8_t)(value & 0xF0) | LCD_BL | rs;
    uint8_t lo = (uint8_t)((value << 4) & 0xF0) | LCD_BL | rs;
    uint8_t b[4] = { (uint8_t)(hi | LCD_EN), hi, (uint8_t)(lo | LCD_EN), lo };
    HAL_I2C_Master_Transmit(&hi2c1, LCD_I2C_ADDR, b, 4, LCD_TIMEOUT_MS);
}

static void lcd_cmd(uint8_t c)  { lcd_write_byte(c, 0); }
static void lcd_data(uint8_t d) { lcd_write_byte(d, LCD_RS); }

/* Chuoi khoi tao HD44780 4-bit, moi buoc cach nhau 2 tick (>= 10 ms) bang one-shot task */
static void lcd_init_task(void) {
    switch (init_step) {
        case 0: lcd_write_nibble(0x3); break;
        case 1: lcd_write_nibble(0x3); break;
        case 2: lcd_write_nibble(0x3); break;
        case 3: lcd_write_nibble(0x2); break;     /* chuyen sang che do 4-bit */
        case 4: lcd_cmd(0x28); break;             /* 4-bit, 2 dong, font 5x8   */
        case 5: lcd_cmd(0x0C); break;             /* bat hien thi, tat con tro */
        case 6: lcd_cmd(0x01); break;             /* xoa man hinh (>= 1,6 ms)  */
        case 7:
            lcd_cmd(0x06);                        /* tu tang dia chi           */
            for (int r = 0; r < LCD_ROWS; r++)
                for (int c = 0; c < LCD_COLS; c++) shown[r][c] = ' ';
            cur_row = 0; cur_col = 0;
            ready = 1;
            return;
        default: return;
    }
    init_step++;
    SCH_Add_Task(lcd_init_task, 2, 0);
}

void lcd_init(void) {
    for (int r = 0; r < LCD_ROWS; r++)
        for (int c = 0; c < LCD_COLS; c++) { buf[r][c] = ' '; shown[r][c] = ' '; }
    ready = 0;
    init_step = 0;
    SCH_Add_Task(lcd_init_task, 6, 0);   /* cho ~60 ms sau khi cap nguon */
}

uint8_t lcd_is_ready(void) { return ready; }

void lcd_put_line(int row, const char *text) {
    if (row < 0 || row >= LCD_ROWS) return;
    int i = 0;
    for (; i < LCD_COLS && text[i] != '\0'; i++) buf[row][i] = text[i];
    for (; i < LCD_COLS; i++) buf[row][i] = ' ';
}

void lcd_task(void) {
    if (!ready) return;
    int budget = LCD_CHARS_PER_RUN;

    for (int r = 0; r < LCD_ROWS; r++) {
        for (int c = 0; c < LCD_COLS; c++) {
            if (buf[r][c] == shown[r][c]) continue;

            if (cur_row != r || cur_col != c) {
                lcd_cmd((uint8_t)(0x80 | (r ? 0x40 : 0x00) | c));
                cur_row = r; cur_col = c;
            }
            lcd_data((uint8_t)buf[r][c]);
            shown[r][c] = buf[r][c];

            if (c == LCD_COLS - 1) { cur_row = -1; cur_col = -1; }
            else                   { cur_col = c + 1; }

            if (--budget == 0) return;
        }
    }
}
