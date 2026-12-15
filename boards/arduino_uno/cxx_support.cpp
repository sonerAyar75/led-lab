// boards/arduino_uno/cxx_support.cpp
// avr-gcc'nin standart kutuphanesi bazi C++ destek fonksiyonlarini saglamaz.
#include <stdlib.h>

// Saf sanal fonksiyon yanlislikla cagrilirsa buraya gelinir.
extern "C" void __cxa_pure_virtual() { abort(); }

// Sanal yikici 'delete' operatorune referans uretir.
// Heap kullanmadigimiz icin hic cagrilmaz; sadece baglayiciyi susturur.
void operator delete(void*) noexcept {}
void operator delete(void*, unsigned int) noexcept {}
