/*
 * ir.h
 *
 *  Created on: Nov 26, 2025
 *      Author: sunbeam
 */

#ifndef IR_H_
#define IR_H_

#include "stm32f407xx.h"

void GPIO_Init();
void EXTI0_Init();
void TIM3_ms_Delay(int delay);
void NVIC_Init();
void EXTI0_IRQHandler();
uint8_t IR_Read(void);


#endif /* IR_H_ */


