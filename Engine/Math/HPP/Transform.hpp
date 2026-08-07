#pragma once
#include "Vector3.hpp"
#include "Quaternion.hpp"
#include "Matrix4.hpp"

// Regroupe position + rotation + echelle : l'etat spatial complet d'un objet.
// C'est la brique qui deviendra le "TransformComponent" cote ECS.
class Transform
{
public:
    Vector3 position;
    Quaternion rotation;
    Vector3 scale;

    Transform();

    Matrix4 GetWorldMatrix() const;

    // utilitaires directionnels, pratiques pour bouger un objet "selon sa propre orientation"
    Vector3 GetForward() const;
    Vector3 GetRight() const;
    Vector3 GetUp() const;
};
