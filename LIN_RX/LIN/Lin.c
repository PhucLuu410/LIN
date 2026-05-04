#include "Lin.h"

static void Clock_Port_Pin_Init(void)
{
    RCC->CR |= (1 << 0);
    RCC->APB2ENR |= (1 << 0);
    RCC->APB2ENR |= (1 << 2);
    RCC->APB2ENR |= (1 << 14);

    GPIOA->CRH &= ~(0xF << 4); // TX A9 RX A10
    GPIOA->CRH &= ~(0xF << 8); // TX A9 RX A10
    GPIOA->CRH |= (0xB << 4);  // TX A9
    GPIOA->CRH |= (0x8 << 8);  // RX A10
    GPIOA->ODR |= (1 << 10);
}

void Lin_Init(void)
{
    Clock_Port_Pin_Init();
    USART1->CR1 |= (1 << 3) | (1 << 2);
    USART1->CR2 |= (1 << 14);
    USART1->BRR = 0x341;
    USART1->CR1 |= (1 << 13);
}

static void Lin_SendBreak(void)
{
    while (!(USART1->SR & (1 << 6)))
        ;
    USART1->CR1 |= (1 << 0);
}

static void Lin_Send(uint8_t data)
{
    while (!(USART1->SR & (1 << 7)))
        ;
    USART1->DR = data;
}

static uint8_t Lin_MakeID(uint8_t id)
{
    uint8_t p0 = ((id >> 0) ^ (id >> 1) ^ (id >> 2) ^ (id >> 4)) & 0x01;
    uint8_t p1 = ~((id >> 1) ^ (id >> 3) ^ (id >> 4) ^ (id >> 5)) & 0x01;

    return (id & 0x3F) | (p0 << 6) | (p1 << 7);
}

static uint8_t Lin_Checksum(uint8_t data)
{
    return ~data;
}

void Lin_SendFrame(uint8_t id, uint8_t data)
{
    uint8_t pid = Lin_MakeID(id);

    Lin_SendBreak();

    Lin_Send(0x55); // SYNC
    Lin_Send(pid);  // ID + parity

    Lin_Send(data);               // DATA
    Lin_Send(Lin_Checksum(data)); // CHECKSUM
}

int Lin_ReceiveNonBlocking(uint8_t *data)
{
    if (USART1->SR & (1 << 5)) // RXNE
    {
        *data = (uint8_t)USART1->DR;
        return 1; // có data
    }

    return 0; // chưa có data
}