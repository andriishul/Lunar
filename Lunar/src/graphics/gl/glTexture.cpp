#include "glTexture.hpp"
#include <glad/glad.h>
#include <cmath>
#include <algorithm>

namespace lunar::opengl {

    static GLenum to_internal_format(TEXTURE_TYPE type) 
    {
        switch (type) 
        {
            case TEXTURE_TYPE::RGBA8: return GL_SRGB8_ALPHA8;
            case TEXTURE_TYPE::RG8: return GL_RG8;
            case TEXTURE_TYPE::RGB8: return GL_RGB8;
            case TEXTURE_TYPE::R8: return GL_R8;
        }
        LOG(TEXTURE_TYPE_NOT_FOUND) << LOG_ENDL;
        return GL_RGB;
    }

    static GLenum to_base_format(TEXTURE_TYPE type) 
    {
        switch (type) 
        {     
            case TEXTURE_TYPE::RGBA8: return GL_RGBA;
            case TEXTURE_TYPE::RG8: return GL_RG;
            case TEXTURE_TYPE::RGB8: return GL_RGB;
            case TEXTURE_TYPE::R8: return GL_RED;
        }
        LOG(TEXTURE_TYPE_NOT_FOUND) << LOG_ENDL;
        return GL_RGB;
    }

    glBindlessTexture::glBindlessTexture(const TextureSource& src)
        : m_specs(TextureSpecs
            {
                .width = src.width,
                .height = src.height,
                .type = src.type
            }), m_handle(0)
    {
        glCreateTextures(GL_TEXTURE_2D, 1, &m_id);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        uint32_t levels =
            static_cast<uint32_t>(std::floor(std::log2(std::max(src.width, src.height)))) + 1;
        glTextureStorage2D(m_id, levels, to_internal_format(src.type), src.width, src.height);
        
        glTextureParameteri(m_id, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTextureParameteri(m_id, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTextureParameteri(m_id, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTextureParameteri(m_id, GL_TEXTURE_WRAP_T, GL_REPEAT);
        
        glTextureSubImage2D(m_id, 0, 0, 0, src.width, src.height, to_base_format(src.type), GL_UNSIGNED_BYTE, src.pixels);

        glGenerateTextureMipmap(m_id);



        m_handle = glGetTextureHandleARB(m_id);
        glMakeTextureHandleResidentARB(m_handle);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    }

    glBindlessTexture::~glBindlessTexture()
    {
        if (m_handle) 
        {
            glMakeTextureHandleNonResidentARB(m_handle);
        }

        if (glIsTexture(m_id)) 
        {
            glDeleteTextures(1, &m_id);
        }
    }

}
