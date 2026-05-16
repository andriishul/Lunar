#pragma once
#include "VertexArray.h"
#include "ShaderProgram.hpp"
#include "UniformBuffer.h"
#include "Texture.hpp"
#include "ShaderStorageBuffer.hpp"
#include "Framebuffer.hpp"

namespace lunar
{
	class LUNAR_EXPORT IGraphicsContext
	{
	public:
		virtual ~IGraphicsContext() = default;

		static IGraphicsContext* createGL();

		virtual void init(const void*) = 0;

		virtual void clear(float_t r, float_t g, float_t b, float_t a) = 0;

		virtual ShaderProgram* createShaderProgram() const = 0;
		virtual VertexBuffer* allocateVertexBuffer(const std::byte* data, uint32_t size) const = 0;
		virtual VertexBuffer* allocateVertexBuffer(uint32_t size) const= 0;

		virtual IndexBuffer* allocateIndexBuffer(const uint32_t* indices, uint32_t size) const = 0;
		virtual IndexBuffer* allocateIndexBuffer(uint32_t size) const = 0;

		virtual VertexArray* genVertexArray() const = 0;

		virtual BindlessTexture* createTexture(const TextureSource& src) const = 0;

		virtual ShaderStorageBuffer* allocateShaderStorageBuffer(uint32_t size) const = 0;
		virtual UniformBuffer* allocateUniformBuffer(uint32_t size) const = 0;

		virtual Framebuffer* createFramebuffer() const = 0;


		virtual void drawIndexedMulti(const uint32_t* indexCounts, const void* const* indexOffsets,
			const int32_t* baseVertices, uint32_t drawCount) = 0;
		virtual void drawArraysMulti(const uint32_t* vertexCounts, const uint32_t* vertexOffsets, uint32_t drawCount) = 0;

	
		virtual void set_depth_test(bool enable) = 0;

		virtual void set_depth_write(bool enable) = 0;
	};

}