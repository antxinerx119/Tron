#pragma once

#include "../../../Engine/UI/HPP/UIElement.hpp"

namespace Tron
{
    class Crosshair
    {
    public:
        void SetScreenSize(float width, float height) noexcept;
        void SetColor(UIColor color) noexcept;
        void SetLength(float length) noexcept;
        void SetThickness(float thickness) noexcept;
        void SetGap(float gap) noexcept;

        void Render(IUIRenderer& renderer) const;

    private:
        float m_screenWidth {1920.0F};
        float m_screenHeight {1080.0F};
        float m_length {14.0F};
        float m_thickness {2.0F};
        float m_gap {6.0F};
        UIColor m_color {0.0F, 1.0F, 1.0F, 1.0F};
    };
}
