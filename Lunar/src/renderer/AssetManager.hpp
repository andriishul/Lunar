#pragma once
#include "ResourceManager.hpp"

#include "object/Model.hpp"
namespace lunar 
{
	// List of cached models
	class LUNAR_EXPORT AssetManager
	{
	public:
		AssetManager(ResourceManager& rm);
		~AssetManager();

		void Init();
		/*
		 * Loads a GLB model from disk.
		 * Example path: "assets/character.glb"
		*/
		void LoadGLB(const std::string& name, const std::string& path);
		
		bool UnloadModel(const std::string& name);

		const Model* GetModel(const std::string& name) const;

		const AnimationClip* GetAnimation(const Model& model, const std::string& animName) const;

		const Skeleton* GetSkeleton(const Model& model, uint32_t index) const;
	private:
		ResourceManager& m_rm;
		struct Impl;
		std::unique_ptr<Impl> m_impl;
	};
}