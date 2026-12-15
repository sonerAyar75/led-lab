// core/Chaser.h
// Kosan isik: LED'leri sirayla yakar, ayni anda yalnizca biri yanar.
// Kac LED oldugunu ve hangi pinde olduklarini bilmez; kart dosyasi (app.cpp) verir.
#pragma once
#include <stdint.h>
#include <stddef.h>
#include "ILed.h"

class Chaser {
public:
    // leds: LED isaretcilerinden olusan dizi, count: dizideki LED sayisi.
    Chaser(ILed* const* leds, size_t count, uint32_t stepMs)
        : leds_(leds), count_(count), step_(stepMs) {
        for (size_t i = 0; i < count_; ++i)
            leds_[i]->Off();             // baslangicta hepsi kapali
    }

    void Tick(uint32_t nowMs) {
        if (count_ == 0) return;
        if (nowMs - last_ < step_) return;     // Blinker ile ayni zaman mantigi
        last_ = nowMs;

        if (started_)
            leds_[current_]->Off();            // yanan LED'i sondur
        current_  = started_ ? (current_ + 1) % count_ : 0;
        started_  = true;
        leds_[current_]->On();                 // siradakini yak
    }

    bool   Started() const { return started_; }
    size_t Current() const { return current_; }

private:
    ILed* const* leds_;
    size_t       count_;
    uint32_t     step_;
    uint32_t     last_    = 0;
    size_t       current_ = 0;
    bool         started_ = false;
};
