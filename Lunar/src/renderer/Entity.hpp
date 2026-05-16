#pragma once
#include "AssetManager.hpp"
#include "animation/AnimationState.hpp"
#include "Transform.hpp"

namespace lunar {

	struct Entity
	{
	public:
		std::string name = "";

		Transform transform;
		AnimationState animation;

		bool empty() const { return !model; }
		
		const Model* get_model() const { return model; }

		static inline Entity create(const std::string& name, const AssetManager& assets)
		{
			Entity e;

			e.name = name;
			e.model = assets.GetModel(name);
			

			return e;
		}

		static inline bool destroy(const Entity& e, AssetManager& assets)
		{
			if (!e.empty())
			{
				assets.UnloadModel(e.name);
			}
		}

		inline void play(const AnimationClip& clip) 
		{
			if (!animation.current || (animation.current && animation.next))
				animation.current = &clip;
			else if (animation.current) animation.next = &clip;

			animation.playing = true;
		}

		inline void stop() 
		{
			animation.playing = false;
		}

		inline void update(float_t dt) 
		{
			if (!animation.current) return;
			if (animation.current->duration <= 0.0f) return;

			animation.time += dt;
			animation.time = std::fmod(animation.time, animation.current->duration);
		}
	private:
		const Model* model = nullptr;
	};
}