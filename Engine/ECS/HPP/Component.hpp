#pragma once

// Classe de base pour TOUS les composants (TransformComponent, MeshComponent, ...).
// Un composant ne contient QUE des donnees, jamais de logique de jeu.
class Component
{
public:
    virtual ~Component() = default; // virtuel : indispensable pour detruire correctement
                                     // un composant derive via un pointeur de type Component*
};
