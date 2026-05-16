#pragma once
#include "Renderer.hpp"
#include "AssetManager.hpp"
#include "Entity.hpp"

namespace lunar 
{
	class Scene 
	{
	public:
		virtual void init(AssetManager& assets) = 0;

		virtual void destroy(AssetManager& assets) 
		{
			for (const auto& entity : m_entities)
				assets.UnloadModel(entity.name);
		}
		// Updates animation state each frame.
		virtual void update(float_t dt) 
		{
			for (auto& entity : m_entities)
				entity.update(dt);
		}
		void render(Renderer& renderer, IGraphicsContext& gfx) 
		{
			renderer.begin(); 
			{
				for (const auto& entity : m_entities)
					renderer.submit(entity);
			}
			renderer.end(gfx);
		}
	protected:
		std::vector<Entity> m_entities;
	};
}