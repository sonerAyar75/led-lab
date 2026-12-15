// adapters/avr/AvrPinLed.h
// Herhangi bir AVR portundaki herhangi bir pini LED olarak kullanir.
// Kullanim: AvrPinLed led(PORTB, DDRB, PB5);
#pragma once
#include <stdint.h>
#include "ILed.h"

class AvrPinLed final : public ILed {
public:
    AvrPinLed(volatile uint8_t& port, volatile uint8_t& ddr, uint8_t bit)
        : port_(port), mask_(uint8_t(1u << bit)) {
        ddr |= mask_;                    // pini cikis yap
    }

    void On()  override { port_ |=  mask_; }
    void Off() override { port_ &= uint8_t(~mask_); }

private:
    volatile uint8_t& port_;
    uint8_t           mask_;
};
