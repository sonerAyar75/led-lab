// boards/arduino_uno/main.cpp - Arduino Uno (ATmega328P, 16 MHz)
// Composition root: somut siniflari bilen tek yer.
// Ayni core/Blinker.h STM32 kartlarinda da degismeden kullaniliyor.
#include <avr/io.h>
#include <avr/interrupt.h>
#include "Blinker.h"      // core/
#include "AvrPinLed.h"    // adapters/avr/
#include "timer0.h"

int main() {
    Timer0_Init();
    sei();

    static AvrPinLed led(PORTB, DDRB, PB5);   // D13, kart uzerindeki "L" LED'i
    static Blinker blinker(led, 500);

    for (;;) {
        blinker.Tick(Millis());
    }
}
