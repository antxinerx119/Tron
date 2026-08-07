#pragma once
#include <cstdint>
#include <utility>

using EntityID = uint32_t; // un simple entier suffit a identifier une entite

class Scene; // forward declaration : voir explication dans Entity.inl

// "Poignee" legere sur une entite : elle ne stocke QUE son ID + un pointeur vers sa Scene.
// C'est elle qui permet d'ecrire : entity.AddComponent<Transform>();
class Entity
{
public:
    Entity(EntityID id, Scene* scene);

    template<typename T, typename... Args>
    T* AddComponent(Args&&... args);

    template<typename T>
    T* GetComponent();

    template<typename T>
    bool HasComponent();

    template<typename T>
    void RemoveComponent();

    EntityID GetID() const { return m_id; }

private:
    EntityID m_id;
    Scene* m_scene;
};

// Les DEFINITIONS des methodes template sont dans Entity.inl, inclus a la fin de Scene.hpp.
// Pourquoi ne pas les mettre directement ici ? Parce qu'elles ont besoin de connaitre
// le contenu complet de la classe Scene (pour appeler scene->GetComponentManager()),
// et Scene.hpp a lui-meme besoin d'inclure Entity.hpp pour connaitre la classe Entity.
// Deux fichiers qui s'incluent l'un l'autre = dependance circulaire = erreur de compilation.
// Solution : Entity.hpp declare seulement (pas de corps de fonction template),
// et Entity.inl (avec le vrai code) n'est inclus qu'apres que Scene soit entierement definie.
