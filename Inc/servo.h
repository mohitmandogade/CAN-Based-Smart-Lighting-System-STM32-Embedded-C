/*
 * servo.h
 *
 *  Created on: Dec 2, 2025

 */

#ifndef SERVO_H_
#define SERVO_H_

extern int u;

#include "stm32f407xx.h"
#define ARM_MATH_CM4


void GPIO_Init(void);
void ADC1_Init(void);
void TIM2_Init(void);
void TIM4_ms_Delay(uint32_t delay);
void Servo_Set_Angle(int angle);




#endif /* SERVO_H_ */
