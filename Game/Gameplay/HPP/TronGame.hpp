#pragma once

#include "../../Level/HPP/EnemyWaveManager.hpp"
#include "../../Level/HPP/LevelGenerator.hpp"
#include "../../Menu/HPP/GameManager.hpp"
#include "../../../Engine/UI/HPP/Text.hpp"

#include <cstdint>
#include <vector>

namespace Tron
{
    struct Enemy
    {
        LevelPoint position;
    };

    struct GameInput
    {
        float mouseX {0.0F};
        float mouseY {0.0F};
        float mouseDeltaX {0.0F};
        float mouseDeltaY {0.0F};
        bool windowActive {false};
        bool leftButtonDown {false};
        bool leftButtonPressed {false};
        bool restartPressed {false};
        bool moveForward {false};
        bool moveBackward {false};
        bool moveLeft {false};
        bool moveRight {false};
    };

    class TronGame
    {
    public:
        void Initialize();
        void Update(float deltaTime, const GameInput& input);
        void RenderUI(IUIRenderer& renderer) const;

        [[nodiscard]] bool IsRunning() const noexcept;
        [[nodiscard]] GameStateType GetCurrentStateType() const noexcept;
        [[nodiscard]] const LevelGenerator& GetLevel() const noexcept;
        [[nodiscard]] const std::vector<Enemy>& GetEnemies() const noexcept;
        [[nodiscard]] LevelPoint GetCameraPosition() const noexcept;
        [[nodiscard]] float GetCameraYaw() const noexcept;
        [[nodiscard]] float GetCameraPitch() const noexcept;

    private:
        void ResetGameplay(bool resetScore);
        void UpdateCamera(float deltaTime, const GameInput& input);
        bool Shoot();
        bool UpdateEnemies(float deltaTime, float speedMultiplier);
        static bool RayIntersectsBox(
            LevelPoint origin,
            LevelPoint direction,
            LevelPoint minimum,
            LevelPoint maximum,
            float& distance
        );

        LevelGenerator m_level;
        EnemyWaveManager m_waves;
        GameManager m_gameManager;
        std::vector<Enemy> m_enemies;
        std::size_t m_nextSpawnPoint {0};

        LevelPoint m_cameraPosition {0.0F, 1.0F, -5.0F};
        float m_cameraYaw {0.0F};
        float m_cameraPitch {0.0F};

        Text m_status;
        Text m_hint;
        Text m_feedback;
        float m_feedbackTimer {0.0F};
        GameStateType m_previousState {GameStateType::Splash};
    };
}
