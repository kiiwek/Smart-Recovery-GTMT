#ifndef MAX30102_H
#define MAX30102_H
#include <stdint.h>
#include <stdbool.h>
bool max30102_init(void);
bool max30102_read(uint32_t *red, uint32_t *ir, bool *fresh);
#endif
