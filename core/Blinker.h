// core/Blinker.h
// Is kurali: belirtilen periyotta LED'in durumunu degistir.
// Zamani kendisi okumaz; Tick() ile disaridan alir.
// Bu dosya uc kartta da (Nucleo, Discovery, Uno) ve PC testlerinde AYNEN derlenir.
#pragma once
#include <stdint.h>   // <cstdint> degil: avr-gcc'de C++ basliklari yok
#include "ILed.h"

class Blinker {
public:
    Blinker(ILed& led, uint32_t periodMs) : led_(led), period_(periodMs) {
        led_.Off();                      // baslangic durumu belli olsun
    }

    void Tick(uint32_t nowMs) {
        if (nowMs - last_ < period_) return;   // sayac tasmasina dayanikli
        last_ = nowMs;
        on_ = !on_;
        if (on_) led_.On(); else led_.Off();
    }

    bool IsOn() const { return on_; }

private:
    ILed&    led_;
    uint32_t period_;
    uint32_t last_ = 0;
    bool     on_   = false;
};
