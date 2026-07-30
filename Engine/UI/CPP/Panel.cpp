#include "../HPP/Panel.hpp"

namespace Tron
{
    Panel::Panel()
    {
        m_color = {0.0F, 0.05F, 0.10F, 0.85F};
        m_size = {400.0F, 300.0F};
    }

    void Panel::Render(IUIRenderer& renderer) const
    {
        if (m_visible)
        {
            renderer.DrawRectangle(m_position, m_size, m_color);
        }
    }
}
