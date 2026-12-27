#include <stdint.h>

/* Dia chi thanh ghi STM32F407VG (RM0090) */
#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830UL)
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00UL)
#define GPIOD_ODR     (*(volatile uint32_t *)0x40020C14UL)

static void delay_cycles(volatile uint32_t count)
{
    while (count > 0U) {
        count--;
    }
}

int main(void)
{
    /* 1. Bat clock cho GPIOD (bit 3 trong RCC_AHB1ENR) */
    RCC_AHB1ENR |= (1UL << 3);

    /* 2. Cau hinh PD12 (LED Xanh tren STM32F407 Discovery) la Output (MODER12 = 01) */
    GPIOD_MODER &= ~(3UL << (12U * 2U));
    GPIOD_MODER |=  (1UL << (12U * 2U));

    /* 3. Nhay LED PD12 */
    while (1) {
        GPIOD_ODR ^= (1UL << 12);
        delay_cycles(500000U);
    }
}
