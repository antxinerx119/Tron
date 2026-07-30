#pragma once

#include "UIElement.hpp"

#include <functional>
#include <string>

namespace Tron
{
    enum class ButtonState
    {
        Normal,
        Hovered,
        Pressed,
        Disabled
    };

    class Button final : public UIElement
    {
    public:
        using Callback = std::function<void()>;

        Button();

        void SetText(std::string text);
        void SetCallback(Callback callback);

        void ProcessMouse(
            float mouseX,
            float mouseY,
            bool leftButtonDown,
            bool leftButtonPressed
        );

        void Render(IUIRenderer& renderer) const override;

        [[nodiscard]]
        ButtonState GetState() const noexcept;

    private:
        [[nodiscard]]
        UIColor CurrentColor() const noexcept;

        std::string m_text {"BUTTON"};
        Callback m_callback {};
        ButtonState m_state {ButtonState::Normal};

        UIColor m_normalColor {0.03F, 0.25F, 0.40F, 0.90F};
        UIColor m_hoveredColor {0.00F, 0.75F, 1.00F, 1.00F};
        UIColor m_pressedColor {0.02F, 0.15F, 0.25F, 1.00F};
        UIColor m_disabledColor {0.20F, 0.20F, 0.20F, 0.60F};
    };
}
