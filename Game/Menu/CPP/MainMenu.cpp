#include "../HPP/MainMenu.hpp"
#include "../HPP/GameManager.hpp"

namespace Tron
{
    MainMenu::MainMenu(GameManager& gameManager)
        : m_gameManager(gameManager)
    {
        m_backgroundPanel.SetPosition({710.0F, 260.0F});
        m_backgroundPanel.SetSize({500.0F, 500.0F});

        m_title.SetText("TRON");
        m_title.SetPosition({845.0F, 320.0F});
        m_title.SetScale(3.0F);

        m_playButton.SetText("JOUER");
        m_playButton.SetPosition({830.0F, 500.0F});
        m_playButton.SetCallback([this]()
        {
            m_gameManager.ChangeState(GameStateType::Playing);
        });

        m_quitButton.SetText("QUITTER");
        m_quitButton.SetPosition({830.0F, 590.0F});
        m_quitButton.SetCallback([this]()
        {
            m_gameManager.RequestExit();
        });
    }

    void MainMenu::OnEnter()
    {
    }

    void MainMenu::OnExit()
    {
    }

    void MainMenu::Update(const float deltaTime)
    {
        (void)deltaTime;
    }

    void MainMenu::Render(IUIRenderer& renderer) const
    {
        m_backgroundPanel.Render(renderer);
        m_title.Render(renderer);
        m_playButton.Render(renderer);
        m_quitButton.Render(renderer);
    }

    void MainMenu::ProcessMouse(
        const float mouseX,
        const float mouseY,
        const bool leftButtonDown,
        const bool leftButtonPressed
    )
    {
        m_playButton.ProcessMouse(
            mouseX,
            mouseY,
            leftButtonDown,
            leftButtonPressed
        );

        m_quitButton.ProcessMouse(
            mouseX,
            mouseY,
            leftButtonDown,
            leftButtonPressed
        );
    }

    GameStateType MainMenu::GetType() const noexcept
    {
        return GameStateType::MainMenu;
    }
}
