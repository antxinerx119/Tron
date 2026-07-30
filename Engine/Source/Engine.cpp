#include "Engine.hpp"

namespace Tron
{
    bool Engine::Initialize(const wchar_t* title, int width, int height, const std::wstring& shaderDirectory)
    {
        if (!m_window.Create(title,width,height,&m_input)) return false;
        if (!m_renderer.Initialize(m_window.Handle(),width,height,shaderDirectory)) return false;
        m_time.Reset();
        return true;
    }

    bool Engine::BeginFrame()
    {
        m_input.BeginFrame();
        if (!m_window.PumpMessages()) return false;
        m_time.Tick();
        return true;
    }

    void Engine::EndFrame()
    {
        m_renderer.EndFrame();
    }
}
