#ifndef MAX6675_H
#define MAX6675_H
#include <stdint.h>
#include <stdbool.h>
void max6675_init(void);
bool max6675_read(uint16_t *quarter_c);
#endif
