// boards/arduino_uno/timer0.cpp
#include "timer0.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

static volatile uint32_t s_ms = 0;

void Timer0_Init() {
    // 16 MHz / 64 = 250 kHz -> 250 sayim = 1 ms
    TCCR0A = (1 << WGM01);               // CTC modu
    TCCR0B = (1 << CS01) | (1 << CS00);  // olcekleyici 64
    OCR0A  = 249;                        // 0..249 = 250 sayim
    TIMSK0 = (1 << OCIE0A);              // karsilastirma kesmesini ac
}

ISR(TIMER0_COMPA_vect) {
    ++s_ms;
}

uint32_t Millis() {
    uint32_t ms;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {  // 32 bit okuma 8 bitlik islemcide tek komut degil
        ms = s_ms;
    }
    return ms;
}
