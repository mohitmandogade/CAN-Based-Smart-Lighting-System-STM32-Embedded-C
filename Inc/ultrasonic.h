#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include <stdint.h>

void GPIO_Init(void);
void TIM2_Init(void);
void TIM2_us_Delay(uint32_t us);

#endif
