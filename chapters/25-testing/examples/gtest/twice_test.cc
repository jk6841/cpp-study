#include <gtest/gtest.h>

int Twice(int value) { return value * 2; }

TEST(TwiceTest, DoublesPositiveNumber) { EXPECT_EQ(Twice(3), 6); }

TEST(TwiceTest, KeepsZero) { EXPECT_EQ(Twice(0), 0); }

TEST(TwiceTest, DoublesNegativeNumber) { EXPECT_EQ(Twice(-4), -8); }
