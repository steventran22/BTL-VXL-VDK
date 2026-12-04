#include "dht20.h"
#include "scheduler.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c1;

#define DHT20_TIMEOUT_MS      5
#define DHT20_READ_DELAY_TICK 10      /* 10 tick x 10 ms = 100 ms (>= 80 ms theo datasheet) */

static uint8_t initialized = 0;
static uint8_t valid       = 0;
static int     temp_x10    = 0;
static int     hum_pct     = 0;

static uint8_t crc8(const uint8_t *data, int len) {
    uint8_t crc = 0xFF;
    for (int i = 0; i < len; i++) {
        crc ^= data[i];
        for (int b = 0; b < 8; b++) {
            crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x31) : (uint8_t)(crc << 1);
        }
    }
    return crc;
}

void dht20_init(void) {
    initialized = 0;
    valid = 0;
}

/* Khong dung HAL_Delay: gui lenh do xong thi hen mot one-shot task de doc ket qua */
void dht20_task_trigger(void) {
    if (!initialized) {
        uint8_t status = 0;
        if (HAL_I2C_Master_Receive(&hi2c1, DHT20_I2C_ADDR, &status, 1, DHT20_TIMEOUT_MS) != HAL_OK) {
            valid = 0;
            return;
        }
        initialized = 1;
        if ((status & 0x18) != 0x18) {
            uint8_t init_cmd[3] = {0xBE, 0x08, 0x00};
            HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, init_cmd, 3, DHT20_TIMEOUT_MS);
            return;                         /* do o chu ky sau */
        }
    }

    uint8_t cmd[3] = {0xAC, 0x33, 0x00};
    if (HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, cmd, 3, DHT20_TIMEOUT_MS) == HAL_OK) {
        SCH_Add_Task(dht20_task_read, DHT20_READ_DELAY_TICK, 0);   /* one-shot */
    } else {
        valid = 0;
    }
}

void dht20_task_read(void) {
    uint8_t rx[7];
    if (HAL_I2C_Master_Receive(&hi2c1, DHT20_I2C_ADDR, rx, 7, DHT20_TIMEOUT_MS) != HAL_OK) {
        valid = 0;
        return;
    }
    if (rx[0] & 0x80) return;               /* cam bien con ban, giu gia tri cu */
    if (crc8(rx, 6) != rx[6]) return;       /* sai CRC, bo qua */

    uint32_t raw_h = ((uint32_t)rx[1] << 12) | ((uint32_t)rx[2] << 4) | (rx[3] >> 4);
    uint32_t raw_t = ((uint32_t)(rx[3] & 0x0F) << 16) | ((uint32_t)rx[4] << 8) | rx[5];

    hum_pct  = (int)((raw_h * 100UL) >> 20);
    temp_x10 = (int)((raw_t * 2000UL) >> 20) - 500;
    valid = 1;
}

uint8_t dht20_is_valid(void)    { return valid; }
int     dht20_get_temp_x10(void){ return temp_x10; }
int     dht20_get_hum(void)     { return hum_pct; }
