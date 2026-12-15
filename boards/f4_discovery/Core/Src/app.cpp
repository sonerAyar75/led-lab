// Core/Src/app.cpp - STM32F4-Discovery (STM32F407VG)
// Composition root: somut siniflari bilen tek yer.
// Ayni core/Blinker.h uc kartta da degismeden kullaniliyor; kartlar arasindaki
// tek fark asagidaki port/pin satiri.

#include "main.h"
#include "Blinker.h"
#include "Stm32GpioLed.h"

extern "C" void App_Run(void) {
    __HAL_RCC_GPIOD_CLK_ENABLE();   // dort LED de D portunda, tek satir yeter

    static Stm32GpioLed green (GPIOD, GPIO_PIN_12);   // LD4

    static Blinker b1(green,  500);

    for (;;) {
        const uint32_t now = HAL_GetTick();
        b1.Tick(now);

    }
}
