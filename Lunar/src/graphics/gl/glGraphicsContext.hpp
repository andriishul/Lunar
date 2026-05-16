#pragma once
#include "../IGraphicsContext.hpp"

namespace lunar::opengl {

	class LUNAR_EXPORT glGraphicsContext : public IGraphicsContext
	{
	public:
		virtual void init(const void*) override;

		virtual void clear(float_t r, float_t g, float_t b, float_t a) override;
		

		virtual ShaderProgram* createShaderProgram() const override;
		virtual VertexBuffer* allocateVertexBuffer(const std::byte* data, uint32_t size) const override;
		virtual VertexBuffer* allocateVertexBuffer(uint32_t size) const override;

		virtual IndexBuffer* allocateIndexBuffer(const uint32_t* indices, uint32_t size) const override;
		virtual IndexBuffer* allocateIndexBuffer(uint32_t size) const override;

		virtual VertexArray* genVertexArray() const override;


		virtual BindlessTexture* createTexture(const TextureSource& src) const override;

		virtual ShaderStorageBuffer* allocateShaderStorageBuffer(uint32_t size) const override;
		virtual UniformBuffer* allocateUniformBuffer(uint32_t size) const override;

		virtual Framebuffer* createFramebuffer() const override;

		virtual void drawIndexedMulti(const uint32_t* indexCounts, const void* const* indexOffsets,
					const int32_t* baseVertices,uint32_t drawCount) override;
		virtual void drawArraysMulti(const uint32_t* vertexCounts, const uint32_t* vertexOffsets, uint32_t drawCount) override;

		virtual void set_depth_test(bool enable) override;

		virtual void set_depth_write(bool enable) override;
	};
}