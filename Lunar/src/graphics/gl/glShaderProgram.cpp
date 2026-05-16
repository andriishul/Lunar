#include "glShaderProgram.hpp"
#include <glad/glad.h>

namespace lunar::opengl {

	std::string glShaderProgram::shader_type(const ShaderType & t) const
	{
		switch (t)
		{
		case ShaderType::VERTEX:
			return "VERTEX_SHADER";
		case ShaderType::FRAGMENT:
			return "FRAGMENT_SHADER";
		default:
			return "UNKNOWN_SHADER";
		}
	}

	bool glShaderProgram::linked(uint32_t id)
	{
		GLint success = GL_FALSE;
		glGetProgramiv(id, GL_LINK_STATUS, &success);
		
		if (success == GL_FALSE)
		{
			GLint length = 0;
			glGetProgramiv(id, GL_INFO_LOG_LENGTH, &length);
			if (length > 0)
			{
				std::string log(length, 0);
				glGetProgramInfoLog(id, length, nullptr, log.data());
				onError("Shader program linking failed: " + log);
			}
			else
			{
				onError("Shader program linking failed with no info log.");
			}
		}
		return static_cast<bool>(success);
	}


	glShaderProgram::glShaderProgram() : m_id(glCreateProgram())
	{

	}

	glShaderProgram::~glShaderProgram()
	{
		if (glIsProgram(m_id))
			glDeleteProgram(m_id);
	}

	ShaderProgram * glShaderProgram::add_from_source(ShaderType type, const std::string & source)
	{
		GLenum GLshaderType = -1;
		if (std::find(m_attachedTypes.begin(), m_attachedTypes.end(), type) != m_attachedTypes.end())
		{
			onError(shader_type(type) + " already attached this program.");
			return this;
		}
		
		if (!(source.length() > 0))
		{
			onError(shader_type(type) + " is empty.");
			return this;
		}

		switch (type)
		{
		case glShaderProgram::VERTEX:
			GLshaderType = GL_VERTEX_SHADER;
			break;
		case glShaderProgram::FRAGMENT:
			GLshaderType = GL_FRAGMENT_SHADER;
			break;
		default:
			onError(shader_type(type) + " is unknown shader.");
			break;
		}

		m_attachedTypes.push_back(type);

		const char* src = source.c_str();

		uint32_t shaderId = glCreateShader(GLshaderType);

		glShaderSource(shaderId, 1, &src, 0);

		glCompileShader(shaderId);
		checkCompileErrors(shaderId, type);

		glAttachShader(m_id, shaderId);
		m_shaderIds.push_back(shaderId);
		return this;
	}

	ShaderProgram * glShaderProgram::add_from_file(ShaderType type, const std::string & file)
	{
		return add_from_source(type, reader::TextReader{}(file));
	}
	bool glShaderProgram::link()
	{
		glLinkProgram(m_id);

		for (const auto& shaderId : m_shaderIds) 
		{
			glDetachShader(m_id, shaderId);
			glDeleteShader(shaderId);
		}

		m_shaderIds.clear();
		return linked(m_id);
	}

	void glShaderProgram::use()
	{
		glUseProgram(m_id);
	}

	void glShaderProgram::set_uniform(const std::string& name, int32_t value) const
	{
		GLuint location = glGetUniformLocation(m_id, name.c_str());

		glProgramUniform1i(m_id, location, value);
	}

	void glShaderProgram::checkCompileErrors(uint32_t shaderId, ShaderType type) const
	{
		GLint length = 0;
		glGetShaderiv(shaderId, GL_INFO_LOG_LENGTH, &length);
		if (length > 0)
		{
			std::string typeStr(length, 0);
			glGetShaderInfoLog(shaderId, length, nullptr, typeStr.data());
			onError(shader_type(type) + typeStr);
		}
	}

	void glShaderProgram::onError(const std::string& msg) const
	{
		LOG(SHADER_ERROR) << msg << LOG_ENDL;
	}

}