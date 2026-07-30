#pragma once

#include <cstdint>
#include <string>

namespace Tron
{
    struct UIVector2
    {
        float x {0.0F};
        float y {0.0F};
    };

    struct UIColor
    {
        float r {1.0F};
        float g {1.0F};
        float b {1.0F};
        float a {1.0F};
    };

    class IUIRenderer
    {
    public:
        virtual ~IUIRenderer() = default;

        virtual void DrawRectangle(
            UIVector2 position,
            UIVector2 size,
            UIColor color
        ) = 0;

        virtual void DrawText(
            const std::string& text,
            UIVector2 position,
            float scale,
            UIColor color
        ) = 0;
    };

    class UIElement
    {
    public:
        virtual ~UIElement() = default;

        virtual void Update(float deltaTime)
        {
            (void)deltaTime;
        }

        virtual void Render(IUIRenderer& renderer) const = 0;

        [[nodiscard]]
        bool ContainsPoint(float x, float y) const noexcept
        {
            return x >= m_position.x
                && x <= m_position.x + m_size.x
                && y >= m_position.y
                && y <= m_position.y + m_size.y;
        }

        void SetPosition(UIVector2 position) noexcept { m_position = position; }
        void SetSize(UIVector2 size) noexcept { m_size = size; }
        void SetColor(UIColor color) noexcept { m_color = color; }
        void SetVisible(bool visible) noexcept { m_visible = visible; }
        void SetEnabled(bool enabled) noexcept { m_enabled = enabled; }
        void SetLayer(std::int32_t layer) noexcept { m_layer = layer; }

        [[nodiscard]] UIVector2 GetPosition() const noexcept { return m_position; }
        [[nodiscard]] UIVector2 GetSize() const noexcept { return m_size; }
        [[nodiscard]] UIColor GetColor() const noexcept { return m_color; }
        [[nodiscard]] bool IsVisible() const noexcept { return m_visible; }
        [[nodiscard]] bool IsEnabled() const noexcept { return m_enabled; }
        [[nodiscard]] std::int32_t GetLayer() const noexcept { return m_layer; }

    protected:
        UIVector2 m_position {};
        UIVector2 m_size {};
        UIColor m_color {};
        bool m_visible {true};
        bool m_enabled {true};
        std::int32_t m_layer {0};
    };
}
