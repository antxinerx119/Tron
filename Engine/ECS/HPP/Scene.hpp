#pragma once
#include "Entity.hpp"
#include "EntityManager.hpp"
#include "ComponentManager.hpp"
#include <vector>

// Le conteneur global : cree/detruit les entites, possede les managers,
// et sera appelee chaque frame par le GameLoop (scene.Update(deltaTime)).
class Scene
{
public:
    Entity CreateEntity();
    void DestroyEntity(Entity entity);

    ComponentManager& GetComponentManager() { return m_componentManager; }
    EntityManager& GetEntityManager() { return m_entityManager; }

    void Update(float deltaTime); // appelle tous les Systems enregistres

private:
    EntityManager m_entityManager;
    ComponentManager m_componentManager;
    // NOTE : la liste des Systems (RenderSystem, ScriptSystem...) sera ajoutee ici
    // une fois que ces systems existeront (cf. modules des autres membres de l'equipe).
};

// Inclus ICI (et non dans Entity.hpp) car Entity.inl a besoin que Scene soit
// entierement definie juste au-dessus pour pouvoir appeler scene->GetComponentManager().
#include "Entity.inl"
