#include "RendererUploader.hpp"

namespace lunar 
{
	constexpr uint32_t SOME_BONE_COUNT = 128;

	void RendererUploader::preAlloc(ResourceManager& rm)
	{
		if (!rm.create_shader("basic", "shaders/basic/test.vert", "shaders/basic/test.frag"))
		{
			return;
		}

		if (!rm.create_shader_storage_buffer("MaterialBuffer", sizeof(Material)))
		{
			return;
		}
		if (!rm.create_shader_storage_buffer("MeshInstanceBuffer", sizeof(MeshInstance)))
		{
			return;
		}
		if (!rm.create_shader_storage_buffer("BoneBuffer", sizeof(math::mat4) * SOME_BONE_COUNT))
		{
			return;
		}

		m_Shader = rm.get_shader("basic");
		ssbo_MaterialBuffer = rm.get_shader_storage_buffer("MaterialBuffer");
		ssbo_MeshInstanceBuffer = rm.get_shader_storage_buffer("MeshInstanceBuffer");
		ssbo_BoneBuffer = rm.get_shader_storage_buffer("BoneBuffer");
	}
	void RendererUploader::upload(uint32_t indexBase)
	{
		if (m_Shader) 
		{
			m_Shader->set_uniform("u_instanceBase", indexBase);
		}
	}
	void RendererUploader::upload(const FrameBuilder& fb)
	{
		if (!fb.bone_buffer().empty()) 
		{
			if(ssbo_BoneBuffer)
			ssbo_BoneBuffer->update((void*)fb.bone_buffer().data(), 
				fb.bone_buffer().size() * sizeof(math::mat4));
		}

		if (!fb.instances().empty())
		{
			if(ssbo_MeshInstanceBuffer)
			ssbo_MeshInstanceBuffer->update((void*)fb.instances().data(),
				fb.instances().size() * sizeof(MeshInstance));
		}

		if (!fb.material_buffer().empty())
		{
			if(ssbo_MaterialBuffer)
			ssbo_MaterialBuffer->update((void*)fb.material_buffer().data(),
				fb.material_buffer().size() * sizeof(Material));
		}
	}
	void RendererUploader::bind()
	{
		if (m_Shader)
		{
			m_Shader->use();
			ssbo_MeshInstanceBuffer->bind(0);
			ssbo_MaterialBuffer->bind(1);
			ssbo_BoneBuffer->bind(2);
		}
	}
}