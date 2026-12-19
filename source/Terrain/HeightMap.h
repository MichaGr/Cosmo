#pragma once

#include "../Math/Noise/SimplexNoise.h"
#include <cmath>

namespace Terrain {

// A grid coordinate maps to one revolution of each circle per world width.
// Reduce integers first so opposite edges (including negative chunks) sample identically.
constexpr int worldWidth = 512;

inline double angle(int coordinate)
{
    const int wrapped = (coordinate % worldWidth + worldWidth) % worldWidth;
    return wrapped * (6.283185307179586 / worldWidth);
}

inline float heightAt(int x, int z)
{
    const double a = angle(x);
    const double b = angle(z);
    const double value = MathLib::SimplexNoise::octaveNoise(
        std::cos(a), std::cos(b), std::sin(a), std::sin(b), 3, 0.14, 4.5);
    return static_cast<float>(value * 9.5);
}

} // namespace Terrain
