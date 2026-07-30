#include "../HPP/WinScreen.hpp"
#include "../HPP/GameManager.hpp"

namespace Tron
{
    WinScreen::WinScreen(GameManager& gameManager)
        : m_gameManager(gameManager)
    {
        m_title.SetText("VICTOIRE");
        m_title.SetPosition({780.0F, 390.0F});
        m_title.SetScale(2.5F);

        m_menuButton.SetText("RETOUR AU MENU");
        m_menuButton.SetPosition({830.0F, 560.0F});
        m_menuButton.SetCallback([this]()
        {
            m_gameManager.ChangeState(GameStateType::MainMenu);
        });
    }

    void WinScreen::OnEnter() {}
    void WinScreen::OnExit() {}

    void WinScreen::Update(const float deltaTime)
    {
        (void)deltaTime;
    }

    void WinScreen::Render(IUIRenderer& renderer) const
    {
        m_title.Render(renderer);
        m_menuButton.Render(renderer);
    }

    void WinScreen::ProcessMouse(
        const float mouseX,
        const float mouseY,
        const bool leftButtonDown,
        const bool leftButtonPressed
    )
    {
        m_menuButton.ProcessMouse(
            mouseX,
            mouseY,
            leftButtonDown,
            leftButtonPressed
        );
    }

    GameStateType WinScreen::GetType() const noexcept
    {
        return GameStateType::Win;
    }
}
