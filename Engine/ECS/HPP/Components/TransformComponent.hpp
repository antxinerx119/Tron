#pragma once
#include "../Component.hpp"
#include "../../../Math/HPP/Transform.hpp"

// Wrap simplement ta classe Transform (position/rotation/scale) pour l'ECS.
// Quasi toutes les entites visibles/positionnees dans le monde en auront un.
class TransformComponent : public Component
{
public:
    Transform transform;
};
