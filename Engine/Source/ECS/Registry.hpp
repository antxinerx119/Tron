#pragma once
#include <cstdint>
#include <typeindex>
#include <unordered_map>
#include <memory>
#include <vector>
#include <stdexcept>

namespace Tron
{
    using Entity = std::uint32_t;

    class Registry
    {
    public:
        Entity Create()
        {
            return ++m_next;
        }

        template<class T>
        T& Add(Entity entity, T component = {})
        {
            auto& pool = GetPool<T>();
            return pool.data[entity] = std::move(component);
        }

        template<class T>
        bool Has(Entity entity) const
        {
            const auto it = m_pools.find(std::type_index(typeid(T)));
            if (it == m_pools.end()) return false;
            const auto* pool = static_cast<const Pool<T>*>(it->second.get());
            return pool->data.contains(entity);
        }

        template<class T>
        T& Get(Entity entity)
        {
            return GetPool<T>().data.at(entity);
        }

        template<class T>
        void Remove(Entity entity)
        {
            GetPool<T>().data.erase(entity);
        }

    private:
        struct IPool { virtual ~IPool() = default; };
        template<class T>
        struct Pool final : IPool { std::unordered_map<Entity, T> data; };

        template<class T>
        Pool<T>& GetPool()
        {
            const std::type_index key(typeid(T));
            auto it = m_pools.find(key);
            if (it == m_pools.end())
            {
                auto pool = std::make_unique<Pool<T>>();
                auto* ptr = pool.get();
                m_pools.emplace(key, std::move(pool));
                return *ptr;
            }
            return *static_cast<Pool<T>*>(it->second.get());
        }

        Entity m_next {0};
        std::unordered_map<std::type_index, std::unique_ptr<IPool>> m_pools;
    };
}
