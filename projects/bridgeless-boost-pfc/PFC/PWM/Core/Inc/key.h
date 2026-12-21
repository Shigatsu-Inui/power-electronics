#ifndef __KEY_H
#define __KEY_H
#include "stm32g4xx_hal.h"
#include "LED.h"
extern uint8_t Key_Num;
void Key_Init(void);
uint8_t Key_GetNum(void);
uint8_t Key_GetState(void);
void Key_Tick(void);
#endif
