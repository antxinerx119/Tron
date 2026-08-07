#include "../HPP/EntityManager.hpp"

EntityID EntityManager::CreateEntityID()
{
    EntityID id;
    if (!m_freeIDs.empty())
    {
        // on recycle un ID libere plutot que d'en creer un nouveau a l'infini
        id = m_freeIDs.back();
        m_freeIDs.pop_back();
    }
    else
    {
        id = m_nextID;
        ++m_nextID;
    }

    m_aliveIDs.insert(id);
    return id;
}

void EntityManager::DestroyEntityID(EntityID id)
{
    m_aliveIDs.erase(id);
    m_freeIDs.push_back(id); // reutilisable pour la prochaine creation
}

bool EntityManager::IsAlive(EntityID id) const
{
    return m_aliveIDs.find(id) != m_aliveIDs.end();
}
