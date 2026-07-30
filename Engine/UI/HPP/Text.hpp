#pragma once

#include "UIElement.hpp"

#include <string>

namespace Tron
{
    class Text final : public UIElement
    {
    public:
        Text();

        void SetText(std::string text);
        void SetScale(float scale) noexcept;

        [[nodiscard]] const std::string& GetText() const noexcept;
        [[nodiscard]] float GetScale() const noexcept;

        void Render(IUIRenderer& renderer) const override;

    private:
        std::string m_text {};
        float m_scale {1.0F};
    };
}
