#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include <stdint.h>

typedef enum {
    TL_OFF = 0,
    TL_RED,
    TL_GREEN,
    TL_AMBER
} TrafficColor_t;

#define TL_CODE_OFF     0x0
#define TL_CODE_RED     0x3
#define TL_CODE_GREEN   0x2
#define TL_CODE_AMBER   0x1

void           traffic_init(void);
void           traffic_set(int line, TrafficColor_t color);        /* line = 1 hoac 2 */
void           traffic_set_pair(TrafficColor_t c1, TrafficColor_t c2);
void           traffic_set_both(TrafficColor_t color);
TrafficColor_t traffic_get(int line);

#endif /* INC_TRAFFIC_LIGHT_H_ */
