// Core/Src/app.cpp - Nucleo-F446RE
// Composition root: somut siniflari bilen tek yer.
// Ayni core/Blinker.h uc kartta da degismeden kullaniliyor; kartlar arasindaki
// tek fark asagidaki port/pin satiri.
#include "main.h"
#include "Blinker.h"        // core/
#include "Stm32GpioLed.h"   // adapters/stm32/

extern "C" void App_Run(void) {
    __HAL_RCC_GPIOA_CLK_ENABLE();
    static Stm32GpioLed led(GPIOA, GPIO_PIN_5);   // LD2 (yesil), PA5
    static Blinker blinker(led, 500);

    for (;;) {
        blinker.Tick(HAL_GetTick());
    }
}
