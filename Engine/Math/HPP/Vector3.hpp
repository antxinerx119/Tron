#pragma once

class Vector3
{
public:
    float x;
    float y;
    float z;

    Vector3();
    Vector3(float x, float y, float z);

    Vector3 operator+(const Vector3& other) const;
    Vector3 operator-(const Vector3& other) const;
    Vector3 operator*(float scalar) const;
    Vector3 operator-() const; // negation unaire : -v

    float Length() const;
    float Dot(const Vector3& other) const;
    Vector3 Cross(const Vector3& other) const;
    Vector3 Normalized() const;

    static Vector3 Lerp(const Vector3& a, const Vector3& b, float t);

    // constantes utiles, definies dans le .cpp
    static const Vector3 Zero;
    static const Vector3 Up;
    static const Vector3 Right;
    static const Vector3 Forward;
};
