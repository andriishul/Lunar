#pragma once
#include <core/core.h>

#include "math/types.h"


namespace lunar {

	class LUNAR_EXPORT ShaderProgram
	{
	public:
		virtual ~ShaderProgram() = default;

		virtual ShaderProgram* add_vertex_from_file(const std::string&) = 0;
		virtual ShaderProgram* add_vertex_from_source(const std::string&) = 0;

		virtual ShaderProgram* add_fragment_from_file(const std::string&) = 0;
		virtual ShaderProgram* add_fragment_from_source(const std::string&) = 0;


		virtual bool link() = 0;
		virtual void use() = 0;
		virtual void set_uniform(const std::string& name, int32_t value) const = 0;

	protected:
		virtual void onError(const std::string&) const = 0;
	};

}