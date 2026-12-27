#include <stdint.h>

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830UL)
#define GPIOC_MODER   (*(volatile uint32_t *)0x40020800UL)
#define GPIOC_ODR     (*(volatile uint32_t *)0x40020814UL)

static void delay_cycles(volatile uint32_t count)
{
    while (count > 0U) {
        count--;
    }
}

int main(void)
{
    /* 1. Bat clock cho GPIOC (bit 2 trong RCC_AHB1ENR) */
    RCC_AHB1ENR |= (1UL << 2);

    /* 2. Cau hinh PC13 la General Purpose Output (MODER13 = 01) */
    GPIOC_MODER &= ~(3UL << (13U * 2U));
    GPIOC_MODER |=  (1UL << (13U * 2U));

    /* 3. Nhay LED PC13 */
    while (1) {
        GPIOC_ODR ^= (1UL << 13);
        delay_cycles(500000U);
    }
}
