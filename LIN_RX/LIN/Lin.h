#ifndef __LIN_H
#define __LIN_H

#include "stm32f103xb.h"
#include <stdint.h>
#include <stdlib.h>

void Lin_Init(void);
void Lin_SendFrame(uint8_t id, uint8_t data);
int Lin_ReceiveNonBlocking(uint8_t *data);

#endif