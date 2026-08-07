#include "../HPP/Vector3.hpp"
#include <cmath>

const Vector3 Vector3::Zero    = Vector3(0.0f, 0.0f, 0.0f);
const Vector3 Vector3::Up      = Vector3(0.0f, 1.0f, 0.0f);
const Vector3 Vector3::Right   = Vector3(1.0f, 0.0f, 0.0f);
const Vector3 Vector3::Forward = Vector3(0.0f, 0.0f, 1.0f);

Vector3::Vector3()
    : x(0.0f), y(0.0f), z(0.0f)
{
}

Vector3::Vector3(float x, float y, float z)
    : x(x), y(y), z(z)
{
}

Vector3 Vector3::operator+(const Vector3& other) const
{
    return Vector3(x + other.x, y + other.y, z + other.z);
}

Vector3 Vector3::operator-(const Vector3& other) const
{
    return Vector3(x - other.x, y - other.y, z - other.z);
}

Vector3 Vector3::operator*(float scalar) const
{
    return Vector3(x * scalar, y * scalar, z * scalar);
}

Vector3 Vector3::operator-() const
{
    return Vector3(-x, -y, -z);
}

float Vector3::Length() const
{
    return std::sqrt(x * x + y * y + z * z);
}

float Vector3::Dot(const Vector3& other) const
{
    return x * other.x + y * other.y + z * other.z;
}

// produit vectoriel : donne un vecteur perpendiculaire aux deux vecteurs d'entree
Vector3 Vector3::Cross(const Vector3& other) const
{
    return Vector3(
        y * other.z - z * other.y,
        z * other.x - x * other.z,
        x * other.y - y * other.x
    );
}

Vector3 Vector3::Normalized() const
{
    float len = Length();
    if (len == 0.0f)
        return Vector3(0.0f, 0.0f, 0.0f);
    return Vector3(x / len, y / len, z / len);
}

// interpolation lineaire : t=0 -> a, t=1 -> b, t=0.5 -> a mi-chemin de b
Vector3 Vector3::Lerp(const Vector3& a, const Vector3& b, float t)
{
    return a + (b - a) * t;
}
