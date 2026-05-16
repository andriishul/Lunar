#pragma once
#include "../ShaderProgram.hpp"

namespace lunar::opengl {

	class LUNAR_EXPORT glShaderProgram : public ShaderProgram
	{
	private:
		enum ShaderType { VERTEX = 1 << 1, FRAGMENT = 1 << 2 };
	public:
		glShaderProgram();
		virtual ~glShaderProgram() override;
		virtual ShaderProgram* add_vertex_from_file(const std::string& file) { return add_from_file(VERTEX, file); }
		virtual ShaderProgram* add_vertex_from_source(const std::string& src) { return add_from_source(VERTEX, src); }

		virtual ShaderProgram* add_fragment_from_file(const std::string& file) { return add_from_file(FRAGMENT, file); }
		virtual ShaderProgram* add_fragment_from_source(const std::string& src) { return add_from_source(FRAGMENT, src); }

		virtual bool link() override;
		virtual void use() override;

		virtual void set_uniform(const std::string& name, int32_t value) const override;
	protected:
		void checkCompileErrors(uint32_t shaderId, ShaderType type) const;
		virtual void onError(const std::string&) const override;
	private:
		std::vector<ShaderType> m_attachedTypes;
		std::vector<uint32_t> m_shaderIds;
		uint32_t m_id;
		

		ShaderProgram* add_from_source(ShaderType, const std::string&);
		ShaderProgram* add_from_file(ShaderType, const std::string&);
		std::string shader_type(const ShaderType& t) const;
		bool linked(uint32_t id);
	};
}