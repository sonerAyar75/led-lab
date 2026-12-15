// tests/FakeLed.h
// Testler icin sahte LED: donanim surmez, sadece cagrilari sayar.
#pragma once
#include "ILed.h"

class FakeLed final : public ILed {
public:
    int  onCount  = 0;
    int  offCount = 0;
    bool isOn     = false;
    void On()  override { ++onCount;  isOn = true;  }
    void Off() override { ++offCount; isOn = false; }
};
