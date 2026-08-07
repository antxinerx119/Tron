#include "../HPP/Matrix4.hpp"
#include "../HPP/Vector3.hpp"
#include "../HPP/Vector4.hpp"
#include <cmath>
#include <cstring> // pour memset

// NOTE : convention "vecteur colonne" -> on transforme un point avec (Matrice * Vecteur).
// NOTE : convention "main gauche" (left-handed), comme Direct3D nativement.

Matrix4::Matrix4()
{
    std::memset(m, 0, sizeof(m)); // remplit les 16 floats a 0 d'un coup, plus rapide qu'une boucle
}

Matrix4 Matrix4::Identity()
{
    Matrix4 result;
    result.m[0][0] = 1.0f;
    result.m[1][1] = 1.0f;
    result.m[2][2] = 1.0f;
    result.m[3][3] = 1.0f;
    return result;
}

// multiplication matrice * matrice : combine deux transformations en une seule
// (result = this transformation, PUIS other, dans l'ordre mathematique usuel)
Matrix4 Matrix4::operator*(const Matrix4& other) const
{
    Matrix4 result;
    for (int row = 0; row < 4; ++row)
    {
        for (int col = 0; col < 4; ++col)
        {
            float sum = 0.0f;
            for (int k = 0; k < 4; ++k)
                sum += m[row][k] * other.m[k][col];
            result.m[row][col] = sum;
        }
    }
    return result;
}

// applique la matrice a un vecteur 4D (point ou direction en coordonnees homogenes)
Vector4 Matrix4::operator*(const Vector4& v) const
{
    return Vector4(
        m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z + m[0][3] * v.w,
        m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z + m[1][3] * v.w,
        m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z + m[2][3] * v.w,
        m[3][0] * v.x + m[3][1] * v.y + m[3][2] * v.z + m[3][3] * v.w
    );
}

Matrix4 Matrix4::Transposed() const
{
    Matrix4 result;
    for (int row = 0; row < 4; ++row)
        for (int col = 0; col < 4; ++col)
            result.m[row][col] = m[col][row]; // on inverse lignes et colonnes
    return result;
}

// Inverse generale d'une matrice 4x4, via la methode des cofacteurs (methode standard,
// un peu longue mais mecanique : pas besoin de la reecrire a la main, seulement de comprendre
// qu'elle "annule" une transformation : M * M.Inverse() = Identity)
Matrix4 Matrix4::Inverse() const
{
    const float* a = &m[0][0];
    float inv[16];

    inv[0]  =  a[5]*a[10]*a[15] - a[5]*a[11]*a[14] - a[9]*a[6]*a[15] + a[9]*a[7]*a[14] + a[13]*a[6]*a[11] - a[13]*a[7]*a[10];
    inv[4]  = -a[4]*a[10]*a[15] + a[4]*a[11]*a[14] + a[8]*a[6]*a[15] - a[8]*a[7]*a[14] - a[12]*a[6]*a[11] + a[12]*a[7]*a[10];
    inv[8]  =  a[4]*a[9]*a[15]  - a[4]*a[11]*a[13] - a[8]*a[5]*a[15] + a[8]*a[7]*a[13] + a[12]*a[5]*a[11] - a[12]*a[7]*a[9];
    inv[12] = -a[4]*a[9]*a[14]  + a[4]*a[10]*a[13] + a[8]*a[5]*a[14] - a[8]*a[6]*a[13] - a[12]*a[5]*a[10] + a[12]*a[6]*a[9];

    inv[1]  = -a[1]*a[10]*a[15] + a[1]*a[11]*a[14] + a[9]*a[2]*a[15] - a[9]*a[3]*a[14] - a[13]*a[2]*a[11] + a[13]*a[3]*a[10];
    inv[5]  =  a[0]*a[10]*a[15] - a[0]*a[11]*a[14] - a[8]*a[2]*a[15] + a[8]*a[3]*a[14] + a[12]*a[2]*a[11] - a[12]*a[3]*a[10];
    inv[9]  = -a[0]*a[9]*a[15]  + a[0]*a[11]*a[13] + a[8]*a[1]*a[15] - a[8]*a[3]*a[13] - a[12]*a[1]*a[11] + a[12]*a[3]*a[9];
    inv[13] =  a[0]*a[9]*a[14]  - a[0]*a[10]*a[13] - a[8]*a[1]*a[14] + a[8]*a[2]*a[13] + a[12]*a[1]*a[10] - a[12]*a[2]*a[9];

    inv[2]  =  a[1]*a[6]*a[15]  - a[1]*a[7]*a[14]  - a[5]*a[2]*a[15] + a[5]*a[3]*a[14] + a[13]*a[2]*a[7]  - a[13]*a[3]*a[6];
    inv[6]  = -a[0]*a[6]*a[15]  + a[0]*a[7]*a[14]  + a[4]*a[2]*a[15] - a[4]*a[3]*a[14] - a[12]*a[2]*a[7]  + a[12]*a[3]*a[6];
    inv[10] =  a[0]*a[5]*a[15]  - a[0]*a[7]*a[13]  - a[4]*a[1]*a[15] + a[4]*a[3]*a[13] + a[12]*a[1]*a[7]  - a[12]*a[3]*a[5];
    inv[14] = -a[0]*a[5]*a[14]  + a[0]*a[6]*a[13]  + a[4]*a[1]*a[14] - a[4]*a[2]*a[13] - a[12]*a[1]*a[6]  + a[12]*a[2]*a[5];

    inv[3]  = -a[1]*a[6]*a[11]  + a[1]*a[7]*a[10]  + a[5]*a[2]*a[11] - a[5]*a[3]*a[10] - a[9]*a[2]*a[7]   + a[9]*a[3]*a[6];
    inv[7]  =  a[0]*a[6]*a[11]  - a[0]*a[7]*a[10]  - a[4]*a[2]*a[11] + a[4]*a[3]*a[10] + a[8]*a[2]*a[7]   - a[8]*a[3]*a[6];
    inv[11] = -a[0]*a[5]*a[11]  + a[0]*a[7]*a[9]   + a[4]*a[1]*a[11] - a[4]*a[3]*a[9]  - a[8]*a[1]*a[7]   + a[8]*a[3]*a[5];
    inv[15] =  a[0]*a[5]*a[10]  - a[0]*a[6]*a[9]   - a[4]*a[1]*a[10] + a[4]*a[2]*a[9]  + a[8]*a[1]*a[6]   - a[8]*a[2]*a[5];

    float det = a[0]*inv[0] + a[1]*inv[4] + a[2]*inv[8] + a[3]*inv[12];

    Matrix4 result;
    if (det == 0.0f)
        return Identity(); // securite : matrice non-inversible, on evite une division par zero

    float invDet = 1.0f / det;
    float* out = &result.m[0][0];
    for (int i = 0; i < 16; ++i)
        out[i] = inv[i] * invDet;

    return result;
}

Matrix4 Matrix4::CreateTranslation(const Vector3& t)
{
    Matrix4 result = Identity();
    result.m[0][3] = t.x;
    result.m[1][3] = t.y;
    result.m[2][3] = t.z;
    return result;
}

Matrix4 Matrix4::CreateScale(const Vector3& s)
{
    Matrix4 result = Identity();
    result.m[0][0] = s.x;
    result.m[1][1] = s.y;
    result.m[2][2] = s.z;
    return result;
}

Matrix4 Matrix4::CreateRotationX(float radians)
{
    Matrix4 result = Identity();
    float c = std::cos(radians);
    float s = std::sin(radians);
    result.m[1][1] = c;  result.m[1][2] = -s;
    result.m[2][1] = s;  result.m[2][2] = c;
    return result;
}

Matrix4 Matrix4::CreateRotationY(float radians)
{
    Matrix4 result = Identity();
    float c = std::cos(radians);
    float s = std::sin(radians);
    result.m[0][0] = c;   result.m[0][2] = s;
    result.m[2][0] = -s;  result.m[2][2] = c;
    return result;
}

Matrix4 Matrix4::CreateRotationZ(float radians)
{
    Matrix4 result = Identity();
    float c = std::cos(radians);
    float s = std::sin(radians);
    result.m[0][0] = c;  result.m[0][1] = -s;
    result.m[1][0] = s;  result.m[1][1] = c;
    return result;
}

// construit la matrice "View" : positionne/oriente la camera dans le monde (main gauche)
Matrix4 Matrix4::CreateLookAt(const Vector3& eye, const Vector3& target, const Vector3& up)
{
    Vector3 zAxis = (target - eye).Normalized();       // direction "avant" de la camera
    Vector3 xAxis = up.Cross(zAxis).Normalized();      // direction "droite"
    Vector3 yAxis = zAxis.Cross(xAxis);                // direction "haut" recalculee (orthogonale garantie)

    Matrix4 result = Identity();
    result.m[0][0] = xAxis.x; result.m[0][1] = xAxis.y; result.m[0][2] = xAxis.z; result.m[0][3] = -xAxis.Dot(eye);
    result.m[1][0] = yAxis.x; result.m[1][1] = yAxis.y; result.m[1][2] = yAxis.z; result.m[1][3] = -yAxis.Dot(eye);
    result.m[2][0] = zAxis.x; result.m[2][1] = zAxis.y; result.m[2][2] = zAxis.z; result.m[2][3] = -zAxis.Dot(eye);
    return result;
}

// construit la matrice "Projection" : transforme la scene 3D en coordonnees d'ecran (main gauche, z dans [0,1])
Matrix4 Matrix4::CreatePerspective(float fovYRadians, float aspectRatio, float nearZ, float farZ)
{
    float yScale = 1.0f / std::tan(fovYRadians * 0.5f);
    float xScale = yScale / aspectRatio;

    Matrix4 result; // matrice de zeros, on remplit seulement les cases necessaires
    result.m[0][0] = xScale;
    result.m[1][1] = yScale;
    result.m[2][2] = farZ / (farZ - nearZ);
    result.m[2][3] = -nearZ * farZ / (farZ - nearZ);
    result.m[3][2] = 1.0f;
    return result;
}
