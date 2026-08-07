#pragma once
#include "../Component.hpp"
#include <string>

// Reference vers le mesh a afficher. Le contenu reel (buffers Direct3D, vertices...)
// sera gere par le module Renderer d'Antoine ; ce composant ne fait que POINTER dessus.
class MeshComponent : public Component
{
public:
    std::string meshPath;   // ex: chemin du fichier .obj/.fbx, ou nom d'une primitive procedurale
    bool visible = true;    // permet de cacher un mesh sans le supprimer
};
