#include <gtest/gtest.h>
#include "classes.h"

// Тести для класу Money
TEST(MoneyTest, Addition) {
    Money m1(10, 50);
    Money m2(5, 70);
    Pair* res = m1.add(&m2);

    EXPECT_EQ((long)res->first, 16);    // 10+5=15 + 1 грн з копійок
    EXPECT_EQ((int)res->second, 20);   // 50+70=120 коп = 1грн 20коп
    delete res;
}

TEST(MoneyTest, Subtraction) {
    Money m1(10, 20);
    Money m2(5, 50);
    Pair* res = m1.sub(&m2);

    EXPECT_EQ((long)res->first, 4);    // 10.20 - 5.50 = 4.70
    EXPECT_EQ((int)res->second, 70);
    delete res;
}

// Тести для класу Complex
TEST(ComplexTest, Addition) {
    Complex c1(2.0, 3.0);
    Complex c2(1.0, -1.0);
    Pair* res = c1.add(&c2);

    EXPECT_DOUBLE_EQ(res->first, 3.0);
    EXPECT_DOUBLE_EQ(res->second, 2.0);
    delete res;
}

TEST(ComplexTest, Multiplication) {
    Complex c1(2.0, 3.0); // (2+3i)
    Complex c2(1.0, 2.0); // (1+2i)
    // (2*1 - 3*2) + (2*2 + 3*1)i = -4 + 7i
    Complex* res = static_cast<Complex*>(c1.mul(&c2));

    EXPECT_DOUBLE_EQ(res->first, -4.0);
    EXPECT_DOUBLE_EQ(res->second, 7.0);
    delete res;
}

TEST(ComplexTest, Conjugate) {
    Complex c1(5.0, -10.0);
    Complex* res = static_cast<Complex*>(c1.conj());

    EXPECT_DOUBLE_EQ(res->first, 5.0);
    EXPECT_DOUBLE_EQ(res->second, 10.0);
    delete res;
}