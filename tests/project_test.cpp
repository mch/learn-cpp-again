#include <gtest/gtest.h>

#include "project.h"

TEST(MathTest, SubNumbers) {
    EXPECT_EQ(sub(5, 2), 3);
}

TEST(MathTest, AddPositiveNumbers) {
    EXPECT_EQ(add(2, 3), 5);
    EXPECT_EQ(add(10, 20), 30);
}

TEST(MathTest, AddNegativeNumbers) {
    EXPECT_EQ(add(-2, -3), -5);
    EXPECT_EQ(add(-10, -20), -30);
}

TEST(MathTest, AddMixedNumbers) {
    EXPECT_EQ(add(-5, 10), 5);
    EXPECT_EQ(add(5, -10), -5);
}

TEST(MathTest, AddZero) {
    EXPECT_EQ(add(0, 0), 0);
    EXPECT_EQ(add(5, 0), 5);
    EXPECT_EQ(add(0, 5), 5);
}
