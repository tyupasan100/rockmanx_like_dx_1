#pragma once

#include <unordered_map>
#include <typeindex>
#include <memory>
#include <utility>

#include "Entity.h"

struct IComponentPool
{
	virtual ~IComponentPool() = default;

	virtual void Remove(Entity entity) = 0;
};

template<typename T>
class ComponentPool : public IComponentPool
{
public:

	std::unordered_map<Entity, T> data;

	void Add(Entity entity, const T& component)
	{
		data[entity] = component;
	}

	void Remove(Entity entity) override
	{
		data.erase(entity);
	}

	bool Has(Entity entity) const
	{
		return data.find(entity) != data.end();
	}

	T& Get(Entity entity)
	{
		return data.at(entity);
	}

	const T& Get(Entity entity) const
	{
		return data.at(entity);
	}
};

class World
{
private:

	Entity nextId = 1;

	std::unordered_map<
		std::type_index,
		std::unique_ptr<IComponentPool>
	>pools;

public:

	Entity CreateEntity()
	{
		return nextId++;
	}

	template<typename T>
	ComponentPool<T>& GetPool()
	{
		std::type_index type = typeid(T);

		auto it = pools.find(type);

		if (it == pools.end())
		{
			auto pool = std::make_unique<ComponentPool<T>>();

			auto* ptr = pool.get();

			pools[type] = std::move(pool);

			return *static_cast<ComponentPool<T>*>(ptr);
		}

		return *static_cast<ComponentPool<T>*>(
			it->second.get()
			);

	}

	template<typename T>
	void AddComponent(Entity entity, const T& component)
	{
		GetPool<T>().Add(entity, component);
	}

	template<typename T>
	bool HasComponent(Entity entity)
	{
		return GetPool<T>().Has(entity);
	}

	template<typename T>
	T& GetComponent(Entity entity)
	{
		return GetPool<T>().Get(entity);
	}

	template<typename T>
	void RemoveComponent(Entity entity)
	{
		GetPool<T>().Remove(entity);
	}

	void DestroyEntity(Entity entity)
	{
		for (auto& [type, pool] : pools)
		{
			pool->Remove(entity);
		}
	}
};