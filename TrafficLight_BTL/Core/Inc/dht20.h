#ifndef INC_DHT20_H_
#define INC_DHT20_H_

#include <stdint.h>

#define DHT20_I2C_ADDR   (0x38 << 1)   /* dia chi 7-bit 0x38, da dich trai 1 bit cho HAL */

void    dht20_init(void);
void    dht20_task_trigger(void);      /* task chu ky 2 s: gui lenh do, hen task doc sau 100 ms */
void    dht20_task_read(void);         /* one-shot task: doc ket qua (duoc dht20_task_trigger them vao) */

uint8_t dht20_is_valid(void);
int     dht20_get_temp_x10(void);      /* nhiet do x10 (do C), vd 285 = 28,5 C */
int     dht20_get_hum(void);           /* do am, % */

#endif /* INC_DHT20_H_ */
