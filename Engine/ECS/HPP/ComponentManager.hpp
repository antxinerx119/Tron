#pragma once
#include "Entity.hpp"
#include <unordered_map>
#include <memory>
#include <typeindex>

// Base "vide" purement technique : sert seulement a pouvoir stocker
// des ComponentArray<T> de types DIFFERENTS dans le meme conteneur (via des pointeurs sur IComponentArray).
class IComponentArray
{
public:
    virtual ~IComponentArray() = default;
};

// Stockage concret pour UN type de composant T donne (ex: ComponentArray<MeshComponent>).
// Un vrai moteur utiliserait un tableau contigu pour la performance cache ;
// ici on garde une map (EntityID -> composant) pour la simplicite et la clarte.
template<typename T>
class ComponentArray : public IComponentArray
{
public:
    std::unordered_map<EntityID, std::unique_ptr<T>> components;
};

// Point d'entree unique pour ajouter/recuperer/supprimer des composants de N'IMPORTE QUEL type.
class ComponentManager
{
public:
    template<typename T, typename... Args>
    T* AddComponent(EntityID entity, Args&&... args)
    {
        auto component = std::make_unique<T>(std::forward<Args>(args)...); // construit le composant avec ses arguments
        T* rawPtr = component.get();
        GetOrCreateArray<T>().components[entity] = std::move(component);
        return rawPtr;
    }

    template<typename T>
    T* GetComponent(EntityID entity)
    {
        auto& arr = GetOrCreateArray<T>().components;
        auto it = arr.find(entity);
        if (it == arr.end())
            return nullptr;
        return it->second.get();
    }

    template<typename T>
    bool HasComponent(EntityID entity)
    {
        return GetComponent<T>(entity) != nullptr;
    }

    template<typename T>
    void RemoveComponent(EntityID entity)
    {
        GetOrCreateArray<T>().components.erase(entity);
    }

    // renvoie TOUS les composants d'un type T (utile pour un System qui parcourt toutes les entites concernees)
    template<typename T>
    std::unordered_map<EntityID, std::unique_ptr<T>>& GetAllComponents()
    {
        return GetOrCreateArray<T>().components;
    }

private:
    // une entree par TYPE de composant (type_index = identifiant unique pour chaque type C++ a l'execution)
    std::unordered_map<std::type_index, std::unique_ptr<IComponentArray>> m_arrays;

    template<typename T>
    ComponentArray<T>& GetOrCreateArray()
    {
        std::type_index typeIdx(typeid(T));
        auto it = m_arrays.find(typeIdx);
        if (it == m_arrays.end())
        {
            // premiere fois qu'on demande ce type T : on cree son stockage
            it = m_arrays.emplace(typeIdx, std::make_unique<ComponentArray<T>>()).first;
        }
        // le stockage EST forcement un ComponentArray<T> car on l'a cree comme tel juste au-dessus
        // (ou lors d'un appel precedent avec le meme T) : le static_cast est donc sur
        return *static_cast<ComponentArray<T>*>(it->second.get());
    }
};
