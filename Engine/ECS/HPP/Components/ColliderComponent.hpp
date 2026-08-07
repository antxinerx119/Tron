#pragma once
#include "../Component.hpp"
#include "../../../Math/HPP/Vector3.hpp"

enum class ColliderShape
{
    Sphere,
    Box
};

// Forme de collision simple, utilisee par le module Physics de Nelson
// pour la detection de collisions (CollisionManager, Raycast...).
class ColliderComponent : public Component
{
public:
    ColliderShape shape = ColliderShape::Sphere;

    float radius = 1.0f;        // utilise si shape == Sphere
    Vector3 halfExtents{1.0f, 1.0f, 1.0f}; // utilise si shape == Box (demi-tailles sur x/y/z)

    bool isTrigger = false;     // true = detecte la collision sans bloquer physiquement (ex: zone de score)
};
