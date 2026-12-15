#pragma once
#include "stm32f4xx_hal.h"   // F446RE ve F407 ayni HAL ailesi
#include "ILed.h"

class Stm32GpioLed final : public ILed {
public:
    // Port saati cagiran tarafindan acilmis olmali (__HAL_RCC_GPIOx_CLK_ENABLE).
    Stm32GpioLed(GPIO_TypeDef* port, uint16_t pin) : port_(port), pin_(pin) {
        GPIO_InitTypeDef cfg{};
        cfg.Pin   = pin;
        cfg.Mode  = GPIO_MODE_OUTPUT_PP;
        cfg.Pull  = GPIO_NOPULL;
        cfg.Speed = GPIO_SPEED_FREQ_LOW;
        HAL_GPIO_Init(port_, &cfg);
    }

    void On()  override { HAL_GPIO_WritePin(port_, pin_, GPIO_PIN_SET); }
    void Off() override { HAL_GPIO_WritePin(port_, pin_, GPIO_PIN_RESET); }

private:
    GPIO_TypeDef* port_;
    uint16_t      pin_;
};
