#ifndef VEC2_H
#define VEC2_H

#include <cmath>

struct Vec2
{
    float _x, _y;

    Vec2(float x = 0, float y = 0) : _x(x), _y(y) {}

    Vec2 operator+(const Vec2& other) const
    {
        return {_x + other._x, _y + other._y};
    }

    Vec2 operator-(const Vec2& other) const
    {
        return {_x - other._x, _y - other._y};
    }

    Vec2 operator*(float scalar) const
    {
        return {_x * scalar, _y * scalar};
    }

    float length() const {
        return std::sqrt(_x * _x + _y * _y);
    }

    Vec2 normalize() const {
        float len = length();
        if (len != 0) {
            return {_x / len, _y / len};
        }
        // Return a zero vector if the length is zero to avoid division by zero
        return {0.0f, 0.0f};
    }
};

#endif
