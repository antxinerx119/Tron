#include "Core/Input.hpp"

namespace Tron
{
    void Input::BeginFrame()
    {
        m_previousKeys = m_keys;
        m_previousMouse = m_mouse;
        m_mouseDeltaX = 0.0f;
        m_mouseDeltaY = 0.0f;
    }

    void Input::SetKey(std::uint32_t key, bool down)
    {
        if (key < m_keys.size()) m_keys[key] = down;
    }

    void Input::SetMouseButton(std::uint32_t button, bool down)
    {
        if (button < m_mouse.size()) m_mouse[button] = down;
    }

    void Input::AddMouseDelta(float dx, float dy)
    {
        m_mouseDeltaX += dx;
        m_mouseDeltaY += dy;
    }

    bool Input::KeyDown(std::uint32_t key) const
    {
        return key < m_keys.size() && m_keys[key];
    }

    bool Input::KeyPressed(std::uint32_t key) const
    {
        return key < m_keys.size() && m_keys[key] && !m_previousKeys[key];
    }

    bool Input::MouseDown(std::uint32_t button) const
    {
        return button < m_mouse.size() && m_mouse[button];
    }

    bool Input::MousePressed(std::uint32_t button) const
    {
        return button < m_mouse.size() && m_mouse[button] && !m_previousMouse[button];
    }

    float Input::MouseDeltaX() const noexcept { return m_mouseDeltaX; }
    float Input::MouseDeltaY() const noexcept { return m_mouseDeltaY; }
}
