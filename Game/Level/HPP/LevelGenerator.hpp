#pragma once

#include <cstdint>
#include <vector>

namespace Tron
{
    struct LevelPoint
    {
        float x {0.0F};
        float y {0.0F};
        float z {0.0F};
    };

    struct LevelObstacle
    {
        LevelPoint position {};
        LevelPoint size {1.0F, 1.0F, 1.0F};
    };

    class LevelGenerator
    {
    public:
        void Generate(
            std::uint32_t seed,
            std::uint32_t obstacleCount,
            float levelLength
        );

        [[nodiscard]]
        const std::vector<LevelObstacle>& GetObstacles() const noexcept;

        [[nodiscard]]
        const std::vector<LevelPoint>& GetEnemySpawnPoints() const noexcept;

    private:
        std::vector<LevelObstacle> m_obstacles;
        std::vector<LevelPoint> m_enemySpawnPoints;
    };
}
