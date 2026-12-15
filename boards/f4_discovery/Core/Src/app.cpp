// Core/Src/app.cpp - STM32F4-Discovery (STM32F407VG)
// Composition root: somut siniflari bilen tek yer.
// Discovery'de dort LED var; dordu Chaser'a (kosan isik) verilir.
// Ayni core/Chaser.h, LED sayisi ve pinleri farkli baska bir kartta da degismeden calisir.
#include "main.h"
#include "Chaser.h"         // core/
#include "Stm32GpioLed.h"   // adapters/stm32/

extern "C" void App_Run(void) {
    __HAL_RCC_GPIOD_CLK_ENABLE();                       // dort LED de D portunda

    static Stm32GpioLed green (GPIOD, GPIO_PIN_12);     // LD4
    static Stm32GpioLed orange(GPIOD, GPIO_PIN_13);     // LD3
    static Stm32GpioLed red   (GPIOD, GPIO_PIN_14);     // LD5
    static Stm32GpioLed blue  (GPIOD, GPIO_PIN_15);     // LD6

    // Kart uzerinde saat yonunde sira: yesil (sol), turuncu (ust), kirmizi (sag), mavi (alt)
    static ILed* const leds[] = { &green, &orange, &red, &blue };
    static Chaser chaser(leds, 4, 150);                 // her 150 ms'de bir sonraki LED

    for (;;) {
        chaser.Tick(HAL_GetTick());
    }
}
