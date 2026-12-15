// core/ILed.h
// Cekirdegin LED'den istedigi her sey: yan ve son.
// Port, pin, register gibi donanim detaylari burada YOK.
#pragma once

class ILed {
public:
    virtual void On() = 0;
    virtual void Off() = 0;
    virtual ~ILed() = default;
};
