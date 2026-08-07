#pragma once

class Vector3;
class Matrix4;

// Une rotation dans l'espace, stockee sous une forme qui evite les problemes
// des angles d'Euler (gimbal lock) et s'interpole proprement (Slerp).
class Quaternion
{
public:
    float x, y, z, w;

    Quaternion();                          // identite : aucune rotation
    Quaternion(float x, float y, float z, float w);

    static Quaternion Identity();
    static Quaternion FromAxisAngle(const Vector3& axis, float radians);

    Quaternion operator*(const Quaternion& other) const; // combine deux rotations
    Vector3 operator*(const Vector3& v) const;             // applique la rotation a un point/direction

    Quaternion Normalized() const;
    Quaternion Conjugate() const; // "inverse" de la rotation (si le quaternion est normalise)

    Matrix4 ToMatrix4() const; // conversion pour l'utiliser dans le calcul de la matrice World

    static Quaternion Slerp(const Quaternion& a, const Quaternion& b, float t);
};
