#pragma once
#include "../Component.hpp"
#include "../../../Math/HPP/Matrix4.hpp"

// Parametres d'une camera. Combine avec le TransformComponent de la meme entite
// (position/rotation de la camera) pour generer les matrices View et Projection.
class CameraComponent : public Component
{
public:
    float fieldOfViewRadians = 1.0472f; // ~60 degres par defaut
    float aspectRatio = 16.0f / 9.0f;
    float nearPlane = 0.1f;
    float farPlane = 1000.0f;

    bool isActive = true; // permet d'avoir plusieurs cameras en scene mais une seule active

    Matrix4 GetProjectionMatrix() const
    {
        return Matrix4::CreatePerspective(fieldOfViewRadians, aspectRatio, nearPlane, farPlane);
    }
};
