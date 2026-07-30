#include "../HPP/LoseScreen.hpp"
#include "../HPP/GameManager.hpp"

namespace Tron
{
    LoseScreen::LoseScreen(GameManager& gameManager)
        : m_gameManager(gameManager)
    {
        m_title.SetText("DEFAITE");
        m_title.SetPosition({805.0F, 350.0F});
        m_title.SetScale(2.5F);
        m_title.SetColor({1.0F, 0.20F, 0.10F, 1.0F});

        m_retryButton.SetText("REJOUER");
        m_retryButton.SetPosition({830.0F, 520.0F});
        m_retryButton.SetCallback([this]()
        {
            m_gameManager.ChangeState(GameStateType::Playing);
        });

        m_menuButton.SetText("RETOUR AU MENU");
        m_menuButton.SetPosition({830.0F, 610.0F});
        m_menuButton.SetCallback([this]()
        {
            m_gameManager.ChangeState(GameStateType::MainMenu);
        });
    }

    void LoseScreen::OnEnter() {}
    void LoseScreen::OnExit() {}

    void LoseScreen::Update(const float deltaTime)
    {
        (void)deltaTime;
    }

    void LoseScreen::Render(IUIRenderer& renderer) const
    {
        m_title.Render(renderer);
        m_retryButton.Render(renderer);
        m_menuButton.Render(renderer);
    }

    void LoseScreen::ProcessMouse(
        const float mouseX,
        const float mouseY,
        const bool leftButtonDown,
        const bool leftButtonPressed
    )
    {
        m_retryButton.ProcessMouse(
            mouseX,
            mouseY,
            leftButtonDown,
            leftButtonPressed
        );

        m_menuButton.ProcessMouse(
            mouseX,
            mouseY,
            leftButtonDown,
            leftButtonPressed
        );
    }

    GameStateType LoseScreen::GetType() const noexcept
    {
        return GameStateType::Lose;
    }
}
