#pragma once
#include "stdint.h"
#include "stdio.h"
#include "string.h"
#include "audio.h"
#include "motor.h"
void PASSWORD_Set(int32_t password);

int32_t PASSWORD_Get(void);
uint8_t PASSWORD_ValidateTempPassword(int32_t  temp);