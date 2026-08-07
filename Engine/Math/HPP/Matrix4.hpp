#pragma once

class Vector3;
class Vector4;

// Matrice 4x4, stockee "row-major" : m[ligne][colonne]
// C'est ce format que la plupart des tutoriels Direct3D utilisent en interne
// (Direct3D utilisera XMMATRIX plus tard, mais on garde notre propre classe pour bien comprendre les maths)
class Matrix4
{
public:
    float m[4][4];

    Matrix4();                 // matrice de zeros
    static Matrix4 Identity(); // matrice identite (ne change rien quand on l'applique)

    Matrix4 operator*(const Matrix4& other) const; // combine deux transformations
    Vector4 operator*(const Vector4& v) const;      // applique la matrice a un vecteur

    Matrix4 Transposed() const;
    Matrix4 Inverse() const; // utile pour la matrice View ou pour annuler une transformation

    static Matrix4 CreateTranslation(const Vector3& t);
    static Matrix4 CreateScale(const Vector3& s);
    static Matrix4 CreateRotationX(float radians);
    static Matrix4 CreateRotationY(float radians);
    static Matrix4 CreateRotationZ(float radians);

    // camera / projection : indispensables pour le module Renderer et Camera
    static Matrix4 CreateLookAt(const Vector3& eye, const Vector3& target, const Vector3& up);
    static Matrix4 CreatePerspective(float fovYRadians, float aspectRatio, float nearZ, float farZ);
};
