#include "ultrasonic.h"
#include "stm32f407xx.h"

/* GPIO: PA5 -> TRIG, PA6 -> ECHO */
void GPIO_Init(void)
{
    RCC->AHB1ENR |= (1 << 0);   // GPIOA clock enable

    // PA5 output
    GPIOA->MODER &= ~(3 << (5 * 2));
    GPIOA->MODER |=  (1 << (5 * 2));

    // PA6 input
    GPIOA->MODER &= ~(3 << (6 * 2));
}

/* TIM2: 1 µs resolution */
void TIM2_Init(void)
{
    RCC->APB1ENR |= (1 << 0);   // TIM2 clock

    TIM2->PSC = 84 - 1;
    TIM2->ARR = 0xFFFFFFFF;
    TIM2->CNT = 0;

    TIM2->CR1 |= (1 << 0);     // Enable timer
}

void TIM2_us_Delay(uint32_t us)
{
    TIM2->CNT = 0;
    while (TIM2->CNT < us);
}
