#include "matrix.hpp"
#include <gtest/gtest.h>

TEST(MatrixInit, InitWorks) {
    Matrix<float> m(5, 5);
    for(int i = 0; i < 5; i++)
    for(int j = 0; j < 5; j++)
    m.setindex(i, j, 1);

    float v = -0.f;
    for(int i = 0; i < 5; i++)
    for(int j = 0; j < 5; j++)
    v += m[i, j];

    EXPECT_TRUE(std::abs(v - 25.0) <= 0.01) << "Fail";
}

