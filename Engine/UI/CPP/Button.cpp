#include "../HPP/Button.hpp"

#include <utility>

namespace Tron
{
    Button::Button()
    {
        m_size = {260.0F, 60.0F};
    }

    void Button::SetText(std::string text)
    {
        m_text = std::move(text);
    }

    void Button::SetCallback(Callback callback)
    {
        m_callback = std::move(callback);
    }

    void Button::ProcessMouse(
        const float mouseX,
        const float mouseY,
        const bool leftButtonDown,
        const bool leftButtonPressed
    )
    {
        if (!m_enabled)
        {
            m_state = ButtonState::Disabled;
            return;
        }

        if (!ContainsPoint(mouseX, mouseY))
        {
            m_state = ButtonState::Normal;
            return;
        }

        m_state = leftButtonDown
            ? ButtonState::Pressed
            : ButtonState::Hovered;

        if (leftButtonPressed && m_callback)
        {
            m_callback();
        }
    }

    void Button::Render(IUIRenderer& renderer) const
    {
        if (!m_visible)
        {
            return;
        }

        renderer.DrawRectangle(m_position, m_size, CurrentColor());

        const UIVector2 textPosition {
            m_position.x + 20.0F,
            m_position.y + 18.0F
        };

        renderer.DrawText(
            m_text,
            textPosition,
            1.0F,
            {1.0F, 1.0F, 1.0F, 1.0F}
        );
    }

    ButtonState Button::GetState() const noexcept
    {
        return m_state;
    }

    UIColor Button::CurrentColor() const noexcept
    {
        switch (m_state)
        {
            case ButtonState::Hovered:
                return m_hoveredColor;
            case ButtonState::Pressed:
                return m_pressedColor;
            case ButtonState::Disabled:
                return m_disabledColor;
            case ButtonState::Normal:
            default:
                return m_normalColor;
        }
    }
}
