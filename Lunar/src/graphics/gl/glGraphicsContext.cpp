#include "glGraphicsContext.hpp"
#include <glad/glad.h>

#include "glShaderProgram.hpp"
#include "glBuffer.h"
#include "glVertexArray.h"
#include "glTexture.hpp"
#include "glShaderStorageBuffer.hpp"
#include "glUniformBuffer.h"
#include "glFramebuffer.hpp"

namespace lunar::opengl
{

	void glGraphicsContext::init(const void* proc)
	{
		if (gladLoadGLLoader((GLADloadproc)proc))
			std::cout << "OpenGL loaded successfully" << std::endl;
		else
			std::cout << "Failed to load OpenGL" << std::endl;
		/*glEnable(GL_DEBUG_OUTPUT);
		glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);

		glDebugMessageCallback(
			[](GLenum source,
				GLenum type,
				GLuint id,
				GLenum severity,
				GLsizei,
				const GLchar* message,
				const void*)
			{
				std::cout
					<< "[OpenGL Debug] "
					<< "ID: " << id
					<< " | Type: " << type
					<< " | Severity: " << severity
					<< " | Message: " << message
					<< '\n';
			},
			nullptr
		);*/
		glEnable(GL_FRAMEBUFFER_SRGB);
		glDepthFunc(GL_LESS);
	}

	void glGraphicsContext::clear(float_t r, float_t g, float_t b, float_t a)
	{
		glClearColor(r, g, b, a);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}

	ShaderProgram* glGraphicsContext::createShaderProgram() const
	{
		return new glShaderProgram;
	}

	VertexBuffer* glGraphicsContext::allocateVertexBuffer(const std::byte* data, uint32_t size) const
	{
		return new glVertexBuffer(data, size);
	}

	VertexBuffer* glGraphicsContext::allocateVertexBuffer(uint32_t size) const
	{
		return new glVertexBuffer(size);
	}

	IndexBuffer* glGraphicsContext::allocateIndexBuffer(const uint32_t* indices, uint32_t size) const
	{
		return new glIndexBuffer(indices, size);
	}

	IndexBuffer* glGraphicsContext::allocateIndexBuffer(uint32_t size) const
	{
		return new glIndexBuffer(size);
	}

	VertexArray* glGraphicsContext::genVertexArray() const
	{
		return new glVertexArray;
	}

	BindlessTexture* glGraphicsContext::createTexture(const TextureSource& src) const
	{
		return new glBindlessTexture(src);
	}

	ShaderStorageBuffer* glGraphicsContext::allocateShaderStorageBuffer(uint32_t size) const
	{
		return new glShaderStorageBuffer(size);
	}

	UniformBuffer* glGraphicsContext::allocateUniformBuffer(uint32_t size) const
	{
		return new glUniformBuffer(size);
	}

	Framebuffer* glGraphicsContext::createFramebuffer() const
	{
		return new glFramebuffer();
	}

	void glGraphicsContext::drawIndexedMulti(
		const uint32_t* indexCounts,
		const void* const* indexOffsets,
		const int32_t* baseVertices,
		uint32_t drawCount)
	{
		glMultiDrawElementsBaseVertex(
			GL_TRIANGLES,
			(const GLsizei*)indexCounts,
			GL_UNSIGNED_INT,
			indexOffsets,
			(GLsizei)drawCount,
			(const GLint*)baseVertices
		);
	}

	void glGraphicsContext::drawArraysMulti(
		const uint32_t* vertexCounts,
		const uint32_t* vertexOffsets,
		uint32_t drawCount)
	{
		glMultiDrawArrays(
			GL_TRIANGLES,
			(const GLint*)vertexOffsets,
			(const GLsizei*)vertexCounts,
			(GLsizei)drawCount
		);
	}

	void glGraphicsContext::set_depth_test(bool enable)
	{
		if (enable)
			glEnable(GL_DEPTH_TEST);
		else 
			glDisable(GL_DEPTH_TEST);
	}

	void glGraphicsContext::set_depth_write(bool enable)
	{
		glDepthMask(enable ? GL_TRUE : GL_FALSE);
	}



}