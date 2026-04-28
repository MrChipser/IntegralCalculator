
#include <iostream>
#include "gtest_lite.h"
#include "integral.hpp"
#include "memtrace.h"

int main() {
    TEST(Functions, Eval) {
        ConstantFunction c(5.0); // f(x) = 5
        EXPECT_DOUBLE_EQ(5.0, c(10.0));
        EXPECT_DOUBLE_EQ(5.0, c(-2.5));

        LinearFunction l(2.0); // f(x) = 2x
        EXPECT_DOUBLE_EQ(8.0, l(4.0));

        QuadraticFunction q(3.0); // f(x) = 3x^2
        EXPECT_DOUBLE_EQ(12.0, q(2.0));

        CubicFunction cb(1.0); // f(x) = x^3
        EXPECT_DOUBLE_EQ(27.0, cb(3.0));
    }
    ENDM

    TEST(SumFunction, Constructor) {
        LinearFunction l(2.0); // f(x) = 2x
        QuadraticFunction q(3.0); // f(x) = 3x^2
        SumFunction sum1(l, q); // f(x) = 2x + 3x^2

        EXPECT_EQ(2, sum1.getSize());
        EXPECT_DOUBLE_EQ(16.0, sum1(2.0)); // 2*2 + 3*4 = 16
    }
    ENDM

    TEST(SumFunction, add) {
        ConstantFunction c(1.0); // f(x) = 1
        LinearFunction l(1.0); // f(x) = x
        QuadraticFunction q(1.0); // f(x) = x^2
        CubicFunction cb(1.0); // f(x) = x^3

        SumFunction sum;
        sum.add(c); // sum(x) = 1
        sum.add(l); // sum(x) = x +1
        sum.add(q); // sum(x) = x^2 + x + 1
        EXPECT_GE(sum.getCapacity(), 4); //IncreaseCapacity();
        sum.add(cb); // sum(x) = x^3 + x^2 + x + 1

        EXPECT_EQ(4, sum.getSize());
        EXPECT_GE(sum.getCapacity(), 4);

        EXPECT_DOUBLE_EQ(15.0, sum(2.0)); // sum(2) = 2^3 + 2^2 + 2 + 1 = 15
    }
    ENDM

    TEST(SumFunction, CopyConstructor) {
        LinearFunction l(2.0);
        SumFunction origin;
        origin.add(l); // origin(x) = 2x

        SumFunction copy(origin); // copy(x) = 2x
        EXPECT_DOUBLE_EQ(4.0, copy(2.0)); // copy(2) = 4

        //deep copy test
        ConstantFunction c(10.0);
        origin.add(c); // origin(x) = 2x + 10
        EXPECT_DOUBLE_EQ(14.0, origin(2.0)); // origin(2) = 2*2 + 10 = 14
        EXPECT_DOUBLE_EQ(4.0, copy(2.0)); // copy(2) = 2*2 = 4

        //=operator test
        SumFunction equals;
        equals = copy; // equals(x) = 2x
        EXPECT_DOUBLE_EQ(4.0, equals(2.0));
    }
    ENDM

    TEST(Integration, TestGood) {
        QuadraticFunction q(1.0); // f(x) = x^2

        double dx = 0.0001;
        double result = RectangleIntegral(q, 0.0, 2.0, dx);

        double expected = 8.0 / 3.0; // integral(x^2) = x^3/3 -> 2^3/3 - 0^3/3 = 8/3
        double error = std::abs(result - expected);
        EXPECT_TRUE(error < 0.01) << "The integration is not precise!";

        LinearFunction l(2.0);
        SumFunction sum(q, l); // f(x) = x^2 + 2x
        double result_sum = RectangleIntegral(sum, 0.0, 1.0, dx);
        double expected_sum = 4.0 / 3.0; // integral(sum) = x^3/3 + 2 -> 2^2/3 + 2 - 0/3 - 2 = 4/3
        EXPECT_TRUE(std::abs(result_sum - expected_sum) < 0.01);
    }
    ENDM

    TEST(Integration, TestBad) {
        QuadraticFunction q(1.0);

        EXPECT_THROW(RectangleIntegral(q, 0.0, 2.0, 0.0), std::invalid_argument);

        EXPECT_THROW(RectangleIntegral(q, 0.0, 2.0, -0.5), std::invalid_argument);

        EXPECT_THROW(RectangleIntegral(q, 5.0, 2.0, 0.1), std::invalid_argument);
    }
    ENDM
    return 0;
}