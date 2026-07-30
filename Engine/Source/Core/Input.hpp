#pragma once
#include "Core/Export.hpp"
#include <array>
#include <cstdint>

namespace Tron
{
    class TRON_API Input
    {
    public:
        void BeginFrame();
        void SetKey(std::uint32_t key, bool down);
        void SetMouseButton(std::uint32_t button, bool down);
        void AddMouseDelta(float dx, float dy);

        [[nodiscard]] bool KeyDown(std::uint32_t key) const;
        [[nodiscard]] bool KeyPressed(std::uint32_t key) const;
        [[nodiscard]] bool MouseDown(std::uint32_t button) const;
        [[nodiscard]] bool MousePressed(std::uint32_t button) const;
        [[nodiscard]] float MouseDeltaX() const noexcept;
        [[nodiscard]] float MouseDeltaY() const noexcept;

    private:
        std::array<bool, 256> m_keys {};
        std::array<bool, 256> m_previousKeys {};
        std::array<bool, 8> m_mouse {};
        std::array<bool, 8> m_previousMouse {};
        float m_mouseDeltaX {0.0f};
        float m_mouseDeltaY {0.0f};
    };
}
