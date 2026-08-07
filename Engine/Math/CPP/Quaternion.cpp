#include "../HPP/Quaternion.hpp"
#include "../HPP/Vector3.hpp"
#include "../HPP/Matrix4.hpp"
#include <cmath>

Quaternion::Quaternion()
    : x(0.0f), y(0.0f), z(0.0f), w(1.0f) // w=1 => rotation "nulle"
{
}

Quaternion::Quaternion(float x, float y, float z, float w)
    : x(x), y(y), z(z), w(w)
{
}

Quaternion Quaternion::Identity()
{
    return Quaternion(0.0f, 0.0f, 0.0f, 1.0f);
}

// construit une rotation d'un certain angle (en radians) autour d'un axe donne
Quaternion Quaternion::FromAxisAngle(const Vector3& axis, float radians)
{
    Vector3 n = axis.Normalized();
    float halfAngle = radians * 0.5f;
    float s = std::sin(halfAngle);
    return Quaternion(n.x * s, n.y * s, n.z * s, std::cos(halfAngle));
}

// multiplication de deux quaternions = composition de deux rotations
// (formule standard du produit de Hamilton)
Quaternion Quaternion::operator*(const Quaternion& other) const
{
    return Quaternion(
        w * other.x + x * other.w + y * other.z - z * other.y,
        w * other.y - x * other.z + y * other.w + z * other.x,
        w * other.z + x * other.y - y * other.x + z * other.w,
        w * other.w - x * other.x - y * other.y - z * other.z
    );
}

// applique la rotation a un vecteur : on convertit v en quaternion pur (w=0),
// on calcule q * v * q_conjugue, puis on ne garde que la partie vectorielle du resultat
Vector3 Quaternion::operator*(const Vector3& v) const
{
    Quaternion qv(v.x, v.y, v.z, 0.0f);
    Quaternion result = (*this) * qv * Conjugate();
    return Vector3(result.x, result.y, result.z);
}

Quaternion Quaternion::Normalized() const
{
    float len = std::sqrt(x * x + y * y + z * z + w * w);
    if (len == 0.0f)
        return Identity();
    return Quaternion(x / len, y / len, z / len, w / len);
}

Quaternion Quaternion::Conjugate() const
{
    return Quaternion(-x, -y, -z, w);
}

// convertit le quaternion en matrice 4x4 equivalente, pour l'integrer au calcul de la matrice World
Matrix4 Quaternion::ToMatrix4() const
{
    Matrix4 result = Matrix4::Identity();

    float xx = x * x, yy = y * y, zz = z * z;
    float xy = x * y, xz = x * z, yz = y * z;
    float wx = w * x, wy = w * y, wz = w * z;

    result.m[0][0] = 1.0f - 2.0f * (yy + zz);
    result.m[0][1] = 2.0f * (xy - wz);
    result.m[0][2] = 2.0f * (xz + wy);

    result.m[1][0] = 2.0f * (xy + wz);
    result.m[1][1] = 1.0f - 2.0f * (xx + zz);
    result.m[1][2] = 2.0f * (yz - wx);

    result.m[2][0] = 2.0f * (xz - wy);
    result.m[2][1] = 2.0f * (yz + wx);
    result.m[2][2] = 1.0f - 2.0f * (xx + yy);

    return result;
}

// interpolation spherique : la bonne facon d'interpoler entre deux rotations
// (contrairement a un Lerp normal, la vitesse de rotation reste constante)
Quaternion Quaternion::Slerp(const Quaternion& a, const Quaternion& b, float t)
{
    float dot = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;

    Quaternion bb = b;
    if (dot < 0.0f) // on prend le chemin le plus court sur la sphere
    {
        bb = Quaternion(-b.x, -b.y, -b.z, -b.w);
        dot = -dot;
    }

    const float EPSILON = 0.9995f;
    if (dot > EPSILON)
    {
        // les deux quaternions sont presque identiques : un simple Lerp suffit (evite une division par ~0)
        Quaternion result(
            a.x + (bb.x - a.x) * t,
            a.y + (bb.y - a.y) * t,
            a.z + (bb.z - a.z) * t,
            a.w + (bb.w - a.w) * t
        );
        return result.Normalized();
    }

    float theta0 = std::acos(dot);
    float theta = theta0 * t;

    float sinTheta0 = std::sin(theta0);
    float s0 = std::cos(theta) - dot * std::sin(theta) / sinTheta0;
    float s1 = std::sin(theta) / sinTheta0;

    return Quaternion(
        a.x * s0 + bb.x * s1,
        a.y * s0 + bb.y * s1,
        a.z * s0 + bb.z * s1,
        a.w * s0 + bb.w * s1
    );
}
