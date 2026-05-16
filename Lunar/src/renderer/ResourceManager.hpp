#pragma once
#include <graphics/IGraphicsContext.hpp>

namespace lunar 
{
	using handle_type = uint32_t;
	static constexpr handle_type INVALID_HANDLE = UINT32_MAX;

	class LUNAR_EXPORT ResourceManager 
	{

	public:

		ResourceManager() = delete;
		ResourceManager(IGraphicsContext& gfx);
		~ResourceManager();

		bool create_shader(const std::string& name, const std::string& vertPath, const std::string& fragPath);
		uint64_t create_texture_handle(const TextureSource& src);
		bool destroy_texture_handle(const uint64_t hTexture);
		bool create_shader_storage_buffer(const std::string& name, uint32_t size);
		bool create_uniform_buffer(const std::string& name, uint32_t size);

		handle_type create_vertex_buffer_handle(const std::byte* vertices, uint32_t size);
		handle_type create_index_buffer_handle(const uint32_t* indices, uint32_t size);
		handle_type create_vertex_array_handle(const MemoryLayout& layout, handle_type hvbo, handle_type hibo = INVALID_HANDLE);
		
		// Destroys VAO -> IBO and VBO
		bool destroy_vertex_array_handle(handle_type hvao);

		UniformBuffer* get_uniform_buffer(const std::string& name) const;
		ShaderStorageBuffer* get_shader_storage_buffer(const std::string& name) const;
		VertexArray* get_vertex_array(handle_type h) const;
		ShaderProgram* get_shader(const std::string& name) const;
	private:
		struct Impl;
		std::unique_ptr<Impl> m_impl;
		IGraphicsContext& m_gfx;
	};
}