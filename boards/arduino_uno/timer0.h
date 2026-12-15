// boards/arduino_uno/timer0.h
#pragma once
#include <stdint.h>

void     Timer0_Init();   // 1 ms'lik kesme kurar
uint32_t Millis();        // acilistan beri gecen ms
