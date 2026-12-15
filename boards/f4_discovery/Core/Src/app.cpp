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
    static Stm32GpioLed orange(GPIOD, GPIO_PIN_13);   // LD3
    static Stm32GpioLed red   (GPIOD, GPIO_PIN_14);   // LD5
    static Stm32GpioLed blue  (GPIOD, GPIO_PIN_15);   // LD6

    static Blinker b1(green,  500);
    static Blinker b2(orange, 250);
    static Blinker b3(red,    1000);
    static Blinker b4(blue,   125);

    for (;;) {
        const uint32_t now = HAL_GetTick();
        b1.Tick(now);
        b2.Tick(now);
        b3.Tick(now);
        b4.Tick(now);
    }
}
