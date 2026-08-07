// Ce fichier n'est JAMAIS inclus directement : il est ajoute au bout de Scene.hpp.
// A cet endroit, Scene est deja completement definie, donc on peut ecrire le vrai code
// des methodes template declarees dans Entity.hpp.

template<typename T, typename... Args>
T* Entity::AddComponent(Args&&... args)
{
    return m_scene->GetComponentManager().AddComponent<T>(m_id, std::forward<Args>(args)...);
}

template<typename T>
T* Entity::GetComponent()
{
    return m_scene->GetComponentManager().GetComponent<T>(m_id);
}

template<typename T>
bool Entity::HasComponent()
{
    return m_scene->GetComponentManager().HasComponent<T>(m_id);
}

template<typename T>
void Entity::RemoveComponent()
{
    m_scene->GetComponentManager().RemoveComponent<T>(m_id);
}
