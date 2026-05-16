#include "glb_image.hpp"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

namespace lunar::glb::material_loader 
{
    
    GLBimage::GLBimage() : width(0), height(0), format(GLBformat::rgb)
    {
    }

    GLBimage::GLBimage(GLBimage&& rv) noexcept : 
        pixels(std::move(rv.pixels)),
        width(rv.width), height(rv.height), format(rv.format)
    {
        rv.width = 0;
        rv.height = 0;
    }

    GLBimage::GLBimage(const std::byte* buffer, uint32_t size, GLBformat desired_format)
        : width(0), height(0), format(desired_format)
    {
        int32_t w = 0, h = 0, c = (int32_t)desired_format;

        stbi_uc* cpixels = stbi_load_from_memory(
            reinterpret_cast<const stbi_uc*>(buffer),
            size,
            &w, &h, &c,
            (int32_t)desired_format
        );

        if (!cpixels) 
        {
            LOG(STBI_LOAD_FROM_MEMORY) << "Failed to load image from memory." << LOG_ENDL;
            return;
        }

        width = (uint32_t)w;
        height = (uint32_t)h;
        format = desired_format;
        c = (int32_t)desired_format;

        pixels.assign(
            reinterpret_cast<std::byte*>(cpixels),
            reinterpret_cast<std::byte*>(cpixels) + (width * height * c)
        );

        stbi_image_free(cpixels);
    }

    GLBimage& GLBimage::operator=(GLBimage&& rv) noexcept
    {
        if (&rv == this) return *this;
        pixels = std::move(rv.pixels);
        width = rv.width;
        height = rv.height;
        format = rv.format;
        return *this;
    }

}
