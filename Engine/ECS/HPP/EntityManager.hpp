#pragma once
#include "Entity.hpp"
#include <vector>
#include <unordered_set>

// Responsable UNIQUEMENT de la creation/destruction des identifiants d'entites (EntityID).
// Ne connait rien des composants : separation stricte des responsabilites.
class EntityManager
{
public:
    EntityID CreateEntityID();
    void DestroyEntityID(EntityID id);
    bool IsAlive(EntityID id) const;

private:
    EntityID m_nextID = 0;              // prochain ID jamais utilise
    std::vector<EntityID> m_freeIDs;    // IDs liberes, a recycler en priorite
    std::unordered_set<EntityID> m_aliveIDs; // ensemble des IDs actuellement vivants
};
