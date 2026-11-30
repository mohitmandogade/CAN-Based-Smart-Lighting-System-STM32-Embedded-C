/*
 * main.c
 * STM32F407 – Bare Metal
 * Fixed syntax errors and warnings
 */

#include "stm32f4xx.h"
#include <stdio.h>

/* User modules headers */
#include "adc.h"
#include "ir.h"
#include "led.h"
#include "servo.h"
#include "uart.h"
#include "ultrasonic.h"

// Note: Ensure GPIO_Init and TIM2_Init are declared in ultrasonic.h
// or replaced with your specific initialization functions.

/* ------------------ Delay Function ------------------ */
void delay_ms(uint32_t ms)
{
    // Increased multiplier slightly for more accurate delay on 16MHz/168MHz
    for(uint32_t i = 0; i < ms * 4000; i++) {
        __NOP();
    }
}

/* ------------------ Ultrasonic Distance (cm) ------------------ */
uint32_t Ultrasonic_GetDistance(void)
{
    uint32_t time_val;

    /* TRIG LOW */
    GPIOA->ODR &= ~(1 << 5);
    TIM2_us_Delay(2);

    /* TRIG HIGH for 10us */
    GPIOA->ODR |= (1 << 5);
    TIM2_us_Delay(10);
    GPIOA->ODR &= ~(1 << 5);

    /* wait for ECHO HIGH (Wait for pin 6 to become 1) */
    while(!(GPIOA->IDR & (1 << 6)));

    TIM2->CNT = 0;

    /* wait for ECHO LOW (Wait for pin 6 to become 0) */
    /* FIXED: Corrected bracket syntax here */
    while(GPIOA->IDR & (1 << 6));

    time_val = TIM2->CNT;

    /* distance = time(us) / 58 */
    return (time_val / 58);
}

/* ------------------ MAIN ------------------ */
int main(void)
{
    char buf[100]; // Increased buffer size to avoid overflow
    uint32_t distance;
    uint16_t adc_val;
    int ir_status;

    /* INITIALIZATION */
    UartInit(9600);
    UartPuts("\r\n--- System Booted ---\r\n");

    LED_Init();
    IR_Init();
    ADC_Init();
    Servo_Init();

    /* Make sure these functions are defined in your ultrasonic.c */
    // If you get errors here, check if these names match your .h files
    GPIO_Init();   // ultrasonic GPIO config
    TIM2_Init();   // 1us timer config

    UartPuts("All Modules Initialized Successfully\r\n");

    /* MAIN LOOP */
    while(1)
    {
        ir_status = IR_Read();
        adc_val   = ADC_Read();
        distance  = Ultrasonic_GetDistance();

        /* ---- Logic: IR Sensor ---- */
        if(ir_status)
        {
            LED_On();
            Servo_SetAngle(90);
            UartPuts("IR DETECTED -> Servo 90\r\n");
        }
        else
        {
            LED_Off();
            Servo_SetAngle(0);
        }

        /* ---- Logic: Ultrasonic Safety ---- */
        if(distance < 15)
        {
            Servo_SetAngle(0);
            UartPuts("Object Too Close! Safety Lock.\r\n");
        }

        /* UART Debugging */
        // Used %lu for uint32_t and %u for uint16_t to clear format warnings
        sprintf(buf, "Dist: %lu cm | ADC: %u | IR: %d\r\n",
                (unsigned long)distance, (unsigned int)adc_val, ir_status);
        UartPuts(buf);

        delay_ms(500);
    }
}
