// tests/ChaserTests.cpp
#include <gtest/gtest.h>
#include "Chaser.h"
#include "FakeLed.h"

// Her test dort sahte LED'le baslar, adim suresi 100 ms.
class ChaserTest : public ::testing::Test {
protected:
    FakeLed a, b, c, d;
    ILed*   leds[4] = { &a, &b, &c, &d };
    Chaser  chaser{ leds, 4, 100 };

    int OnCount() const { return a.isOn + b.isOn + c.isOn + d.isOn; }
};

TEST_F(ChaserTest, BaslangictaHepsiKapalidir) {
    EXPECT_EQ(OnCount(), 0);
    EXPECT_FALSE(chaser.Started());
}

TEST_F(ChaserTest, SureDolmadanHicbirLedYanmaz) {
    chaser.Tick(99);
    EXPECT_EQ(OnCount(), 0);
}

TEST_F(ChaserTest, IlkAdimdaIlkLedYanar) {
    chaser.Tick(100);
    EXPECT_TRUE(a.isOn);
    EXPECT_EQ(OnCount(), 1);
}

TEST_F(ChaserTest, SiraylaIlerler) {
    chaser.Tick(100);
    chaser.Tick(200);
    EXPECT_FALSE(a.isOn);
    EXPECT_TRUE(b.isOn);
    chaser.Tick(300);
    EXPECT_TRUE(c.isOn);
    chaser.Tick(400);
    EXPECT_TRUE(d.isOn);
}

TEST_F(ChaserTest, SonLeddenSonraBasaDoner) {
    for (uint32_t t = 100; t <= 500; t += 100) chaser.Tick(t);   // 5 adim
    EXPECT_TRUE(a.isOn);
    EXPECT_FALSE(d.isOn);
}

TEST_F(ChaserTest, HerAnTekLedYanar) {
    for (uint32_t t = 100; t <= 2000; t += 100) {
        chaser.Tick(t);
        EXPECT_EQ(OnCount(), 1) << "t = " << t;
    }
}

TEST(ChaserBos, LedListesiBosoldugundaCokmez) {
    Chaser chaser(nullptr, 0, 100);
    chaser.Tick(100);
    EXPECT_FALSE(chaser.Started());
}
