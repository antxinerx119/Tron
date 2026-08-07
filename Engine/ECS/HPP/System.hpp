#pragma once

class Scene; // forward declaration : on evite d'inclure Scene.hpp ici (dependance circulaire sinon)

// Classe de base pour TOUTE la logique qui parcourt des entites/composants
// (ex: RenderSystem, PhysicsSystem, ScriptSystem...).
// Un system ne stocke pas de donnees de jeu, il lit/modifie celles des composants.
class System
{
public:
    virtual ~System() = default;
    virtual void Update(Scene& scene, float deltaTime) = 0; // "= 0" : obligatoire a redefinir dans chaque system concret
};
