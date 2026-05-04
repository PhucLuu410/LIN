#include "stm32f103xb.h"
#include "Lin.h"

void delay(volatile uint32_t count)
{
    while (count--)
        ;
}

uint8_t rx;

int main(void)
{
    Lin_Init();
    uint8_t id = 0x12;
    uint8_t data = 0xA5;

    while (1)
    {
        Lin_SendFrame(id, data);
    }
}