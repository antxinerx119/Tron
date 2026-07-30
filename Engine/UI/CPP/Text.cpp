#include "../HPP/Text.hpp"

#include <utility>

namespace Tron
{
    Text::Text()
    {
        m_color = {0.0F, 1.0F, 1.0F, 1.0F};
    }

    void Text::SetText(std::string text)
    {
        m_text = std::move(text);
    }

    void Text::SetScale(const float scale) noexcept
    {
        m_scale = scale;
    }

    const std::string& Text::GetText() const noexcept
    {
        return m_text;
    }

    float Text::GetScale() const noexcept
    {
        return m_scale;
    }

    void Text::Render(IUIRenderer& renderer) const
    {
        if (m_visible)
        {
            renderer.DrawText(m_text, m_position, m_scale, m_color);
        }
    }
}
