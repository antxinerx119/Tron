#include "../HPP/Crosshair.hpp"

namespace Tron
{
    void Crosshair::SetScreenSize(
        const float width,
        const float height
    ) noexcept
    {
        m_screenWidth = width;
        m_screenHeight = height;
    }

    void Crosshair::SetColor(const UIColor color) noexcept
    {
        m_color = color;
    }

    void Crosshair::SetLength(const float length) noexcept
    {
        m_length = length;
    }

    void Crosshair::SetThickness(const float thickness) noexcept
    {
        m_thickness = thickness;
    }

    void Crosshair::SetGap(const float gap) noexcept
    {
        m_gap = gap;
    }

    void Crosshair::Render(IUIRenderer& renderer) const
    {
        const float centerX = m_screenWidth * 0.5F;
        const float centerY = m_screenHeight * 0.5F;

        renderer.DrawRectangle(
            {centerX - m_gap - m_length, centerY - m_thickness * 0.5F},
            {m_length, m_thickness},
            m_color
        );

        renderer.DrawRectangle(
            {centerX + m_gap, centerY - m_thickness * 0.5F},
            {m_length, m_thickness},
            m_color
        );

        renderer.DrawRectangle(
            {centerX - m_thickness * 0.5F, centerY - m_gap - m_length},
            {m_thickness, m_length},
            m_color
        );

        renderer.DrawRectangle(
            {centerX - m_thickness * 0.5F, centerY + m_gap},
            {m_thickness, m_length},
            m_color
        );
    }
}
