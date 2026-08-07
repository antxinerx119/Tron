#include "../HPP/Vector4.hpp"
#include "../HPP/Vector3.hpp"

Vector4::Vector4()
    : x(0.0f), y(0.0f), z(0.0f), w(0.0f)
{
}

Vector4::Vector4(float x, float y, float z, float w)
    : x(x), y(y), z(z), w(w)
{
}

Vector4::Vector4(const Vector3& v, float w)
    : x(v.x), y(v.y), z(v.z), w(w)
{
}

Vector4 Vector4::operator+(const Vector4& other) const
{
    return Vector4(x + other.x, y + other.y, z + other.z, w + other.w);
}

Vector4 Vector4::operator-(const Vector4& other) const
{
    return Vector4(x - other.x, y - other.y, z - other.z, w - other.w);
}

Vector4 Vector4::operator*(float scalar) const
{
    return Vector4(x * scalar, y * scalar, z * scalar, w * scalar);
}

float Vector4::Dot(const Vector4& other) const
{
    return x * other.x + y * other.y + z * other.z + w * other.w;
}
