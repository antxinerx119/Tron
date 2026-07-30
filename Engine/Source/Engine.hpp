#pragma once
#include "Core/Export.hpp"
#include "Core/Time.hpp"
#include "Core/Input.hpp"
#include "Platform/Window.hpp"
#include "Renderer/Renderer.hpp"

namespace Tron
{
    class TRON_API Engine
    {
    public:
        bool Initialize(const wchar_t* title, int width, int height, const std::wstring& shaderDirectory);
        bool BeginFrame();
        void EndFrame();

        [[nodiscard]] Window& GetWindow() noexcept { return m_window; }
        [[nodiscard]] Renderer& GetRenderer() noexcept { return m_renderer; }
        [[nodiscard]] Input& GetInput() noexcept { return m_input; }
        [[nodiscard]] Time& GetTime() noexcept { return m_time; }

    private:
        Window m_window;
        Renderer m_renderer;
        Input m_input;
        Time m_time;
    };
}
