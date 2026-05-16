#pragma once
#include "Entity.hpp"

namespace lunar 
{
	class SceneCollector
	{
	public:
		inline void clear()
		{
			m_Entities.clear();
		}
		inline void insert(const Entity& e) 
		{
			m_Entities.push_back(&e);
		}

		const auto& entities() const { return m_Entities; }

	private:
		std::vector<const Entity*> m_Entities;
	};
}