#pragma once
#include "Math/Math.hpp"
#include <unordered_map>
#include <vector>
#include <cstdint>
#include <cmath>

namespace Tron
{
    class SpatialGrid
    {
    public:
        explicit SpatialGrid(float cellSize = 10.0f) : m_cellSize(cellSize) {}

        void Clear() { m_cells.clear(); }

        void Insert(std::uint32_t id, const Vec3& position)
        {
            m_cells[Key(position)].push_back(id);
        }

        [[nodiscard]]
        std::vector<std::uint32_t> QueryNearby(const Vec3& position) const
        {
            std::vector<std::uint32_t> result;
            const auto [cx, cy, cz] = Cell(position);
            for (int z = -1; z <= 1; ++z)
                for (int y = -1; y <= 1; ++y)
                    for (int x = -1; x <= 1; ++x)
                    {
                        const std::int64_t key = Pack(cx+x, cy+y, cz+z);
                        if (auto it = m_cells.find(key); it != m_cells.end())
                            result.insert(result.end(), it->second.begin(), it->second.end());
                    }
            return result;
        }

    private:
        struct CellCoord { int x; int y; int z; };
        CellCoord Cell(const Vec3& p) const
        {
            return {int(std::floor(p.x/m_cellSize)), int(std::floor(p.y/m_cellSize)), int(std::floor(p.z/m_cellSize))};
        }
        static std::int64_t Pack(int x,int y,int z)
        {
            return (std::int64_t(x & 0x1FFFFF) << 42) |
                   (std::int64_t(y & 0x1FFFFF) << 21) |
                   std::int64_t(z & 0x1FFFFF);
        }
        std::int64_t Key(const Vec3& p) const
        {
            const auto c = Cell(p); return Pack(c.x,c.y,c.z);
        }

        float m_cellSize;
        std::unordered_map<std::int64_t, std::vector<std::uint32_t>> m_cells;
    };
}
