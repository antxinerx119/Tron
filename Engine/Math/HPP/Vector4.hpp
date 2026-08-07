#pragma once

class Vector3; // forward declaration : Vector4 sait qu'un Vector3 existe sans avoir besoin de tout son contenu

class Vector4
{
public:
    float x;
    float y;
    float z;
    float w;

    Vector4();
    Vector4(float x, float y, float z, float w);
    Vector4(const Vector3& v, float w); // pratique pour convertir un point/direction 3D en coordonnees homogenes

    Vector4 operator+(const Vector4& other) const;
    Vector4 operator-(const Vector4& other) const;
    Vector4 operator*(float scalar) const;

    float Dot(const Vector4& other) const;
};
