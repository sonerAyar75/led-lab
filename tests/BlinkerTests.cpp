// tests/BlinkerTests.cpp
#include <gtest/gtest.h>
#include "Blinker.h"
#include "FakeLed.h"

TEST(Blinker, BaslangictaLedKapalidir) {
    FakeLed led;
    Blinker blinker(led, 500);
    EXPECT_FALSE(led.isOn);
}

TEST(Blinker, SureDolmadanLedDegismez) {
    FakeLed led;
    Blinker blinker(led, 500);
    blinker.Tick(499);
    EXPECT_EQ(led.onCount, 0);
}

TEST(Blinker, SureDoluncaLedYanar) {
    FakeLed led;
    Blinker blinker(led, 500);
    blinker.Tick(500);
    EXPECT_TRUE(led.isOn);
}

TEST(Blinker, IkinciPeriyottaLedSoner) {
    FakeLed led;
    Blinker blinker(led, 500);
    blinker.Tick(500);
    blinker.Tick(1000);
    EXPECT_FALSE(led.isOn);
}

TEST(Blinker, SayacTasmasindaDogruCalisir) {
    FakeLed led;
    Blinker blinker(led, 500);
    blinker.Tick(4294967000u);           // tasmadan hemen once
    led.onCount = 0;
    blinker.Tick(200);                   // tasmadan sonra, fark = 496 ms
    EXPECT_EQ(led.onCount, 0);
    blinker.Tick(204);                   // fark = 500 ms
    EXPECT_EQ(led.offCount, 2);          // kurucudaki Off + bu gecis
}
