#ifndef INC_LCD_H_
#define INC_LCD_H_

#include <stdint.h>

#define LCD_I2C_ADDR     (0x21 << 1)

#define LCD_COLS         16
#define LCD_ROWS         2
#define LCD_CHARS_PER_RUN 8     /* so ky tu toi da ghi ra LCD moi lan lcd_task chay */

void    lcd_init(void);                          /* hen chuoi one-shot task khoi tao LCD (khong HAL_Delay) */
void    lcd_put_line(int row, const char *text); /* ghi vao bo dem, tu dong chen/cat cho du 16 ky tu */
void    lcd_task(void);                          /* task chu ky 50 ms: day cac ky tu thay doi ra man hinh */
uint8_t lcd_is_ready(void);

#endif /* INC_LCD_H_ */
