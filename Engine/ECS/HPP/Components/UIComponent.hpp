#pragma once
#include "../Component.hpp"
#include "../../../Math/HPP/Vector2.hpp"
#include <string>

enum class UIElementType
{
    Text,
    Image,
    Panel
};

// Donnees d'affichage UI (score, HUD, menus...), utilisees par le module UI d'Olivier.
class UIComponent : public Component
{
public:
    UIElementType type = UIElementType::Text;
    Vector2 screenPosition;   // position en coordonnees ecran (pas coordonnees monde)
    std::string text;         // utilise si type == Text
    bool visible = true;
};
