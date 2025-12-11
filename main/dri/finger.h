#pragma once
#include "driver/uart.h"
#include "driver/gpio.h"
#include "stdio.h"

#include "utils.h"
#include "audio.h"
void FINGER_Init();
uint8_t FINGER_Sleep(void);
uint8_t FINGER_Enroll(void);
uint8_t FINGER_Identify(void);