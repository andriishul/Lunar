#pragma once
#include "../Texture.hpp"

namespace lunar::opengl
{
	class LUNAR_EXPORT glBindlessTexture : public lunar::BindlessTexture
	{
	public:
		glBindlessTexture(const TextureSource& src);
		~glBindlessTexture() override;

		virtual uint64_t get_handle() const override { return m_handle; }
		virtual TextureSpecs get_specs() const override { return m_specs; }
	private:
		TextureSpecs m_specs;
		uint32_t m_id;
		uint64_t m_handle;
	};
}