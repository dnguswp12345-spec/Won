#include "pch.h"
#include "Vector2D_Test.h"
#include "Vector2D.h"
#include <iostream>
#include <cassert>
#include <cmath>

void RunVector2DTests() {
    // LogManager can be used here if needed, but for now we'll use std::cout or similar
    // for simplicity and to avoid dependency on global state if possible.

    // Orthogonal vectors
    {
        FVector2D v1(1.0f, 0.0f);
        FVector2D v2(0.0f, 1.0f);
        float result = v1.Dot(v2);
        assert(std::abs(result - 0.0f) < 1e-6f);
    }

    // Parallel vectors (same direction)
    {
        FVector2D v1(1.0f, 2.0f);
        FVector2D v2(1.0f, 2.0f);
        float result = v1.Dot(v2);
        assert(std::abs(result - 5.0f) < 1e-6f);
    }

    // Parallel vectors (opposite direction)
    {
        FVector2D v1(1.0f, 1.0f);
        FVector2D v2(-1.0f, -1.0f);
        float result = v1.Dot(v2);
        assert(std::abs(result - (-2.0f)) < 1e-6f);
    }

    // Zero vector
    {
        FVector2D v1(0.0f, 0.0f);
        FVector2D v2(5.0f, 5.0f);
        float result = v1.Dot(v2);
        assert(std::abs(result - 0.0f) < 1e-6f);
    }

    // General vectors
    {
        FVector2D v1(2.0f, 3.0f);
        FVector2D v2(4.0f, 5.0f);
        float result = v1.Dot(v2);
        assert(std::abs(result - 23.0f) < 1e-6f);
    }

    // Negative components
    {
        FVector2D v1(-2.0f, 3.0f);
        FVector2D v2(4.0f, -5.0f);
        float result = v1.Dot(v2);
        assert(std::abs(result - (-23.0f)) < 1e-6f);
    }
}
