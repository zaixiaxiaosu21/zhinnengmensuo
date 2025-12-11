#pragma once

#include "stdint.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#define KEYBOARD_INT 0
#define FINGER_INT  10

void KEYBOARD_Init(void);
uint8_t KEYBOARD_READ(void);