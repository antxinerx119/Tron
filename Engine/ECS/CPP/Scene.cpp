#include "../HPP/Scene.hpp"

Entity Scene::CreateEntity()
{
    EntityID id = m_entityManager.CreateEntityID();
    return Entity(id, this); // "this" = pointeur vers la Scene courante
}

void Scene::DestroyEntity(Entity entity)
{
    m_entityManager.DestroyEntityID(entity.GetID());
    // NOTE : il faudra aussi supprimer tous les composants de cette entite
    // dans chaque ComponentArray<T> existant, une fois que la liste des types
    // de composants utilises sera connue (a completer avec l'equipe).
}

void Scene::Update(float deltaTime)
{
    // NOTE : bouclera sur la liste des Systems une fois qu'ils seront enregistres ici.
    (void)deltaTime; // evite un warning "parametre non utilise" en attendant
}
