#include "../HPP/Transform.hpp"

Transform::Transform()
    : position(Vector3::Zero), rotation(Quaternion::Identity()), scale(1.0f, 1.0f, 1.0f)
{
}

// La matrice World se construit en combinant Scale, puis Rotation, puis Translation,
// TOUJOURS dans cet ordre (S d'abord, T en dernier) : c'est l'ordre standard,
// sinon la mise a l'echelle deforme la position ou la rotation deforme l'echelle.
Matrix4 Transform::GetWorldMatrix() const
{
    Matrix4 s = Matrix4::CreateScale(scale);
    Matrix4 r = rotation.ToMatrix4();
    Matrix4 t = Matrix4::CreateTranslation(position);
    return t * r * s; // lu de droite a gauche : on applique d'abord s, puis r, puis t
}

Vector3 Transform::GetForward() const
{
    return rotation * Vector3::Forward;
}

Vector3 Transform::GetRight() const
{
    return rotation * Vector3::Right;
}

Vector3 Transform::GetUp() const
{
    return rotation * Vector3::Up;
}
