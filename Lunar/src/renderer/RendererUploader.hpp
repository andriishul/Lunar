#pragma once
#include <renderer/ResourceManager.hpp>

#include "FrameBuilder.hpp"

namespace lunar 
{
	class LUNAR_EXPORT RendererUploader 
	{
	public:
		// Prealloc buffers and shaders
		void preAlloc(ResourceManager& rm);
		// Sets the first instance index for this draw batch.
		void upload(uint32_t indexBase);
		// Uploads Framebuilder buffers to gpu
		void upload(const FrameBuilder& fb);
		// Binds all buffers
		void bind();
	private:
		ShaderStorageBuffer* ssbo_MeshInstanceBuffer = nullptr;
		ShaderStorageBuffer* ssbo_MaterialBuffer = nullptr;
		ShaderStorageBuffer* ssbo_BoneBuffer = nullptr;

		ShaderProgram* m_Shader = nullptr;
	};
}