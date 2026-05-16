#pragma once
#include <math/types.h>
#include <math/transform.h>

#include "glb_image.hpp"

#define GLB_NOT_FOUND UINT32_MAX

namespace lunar::glb {

    namespace material_loader 
    {
        struct GLBtexture
        {
            uint32_t imageIndex = GLB_NOT_FOUND;
            uint32_t samplerIndex = GLB_NOT_FOUND;

            GLBimage *image = nullptr;
        };

        struct GLBmaterial
        {
            math::vec4 baseColorFactor{ 1.0f, 1.0f, 1.0f, 1.0f };
            math::vec3 emissiveFactor{ .0f, .0f, .0f };

            float_t roughnessFactor = 0.5f;
            float_t metallicFactor = 0.0f;
            float_t normalScale = 1.0f;
            float_t occlusionStrength = 1.0f;

            uint32_t baseColorTexture = GLB_NOT_FOUND;
            uint32_t normalTexture = GLB_NOT_FOUND;
            uint32_t metallicRoughnessTexture = GLB_NOT_FOUND;
            uint32_t occlusionTexture = GLB_NOT_FOUND;
            uint32_t emissiveTexture = GLB_NOT_FOUND;

            enum class GLBalphaMode { OPAQUE, MASK, BLEND };
            GLBalphaMode alphaMode = GLBalphaMode::OPAQUE;
            float_t alphaCutoff = 0.5f;   
            bool doubleSided = false;
        };
    }


    namespace model_loader
    {
        struct GLBvertex
        {
            math::vec3 POSITION, NORMAL; 
            math::vec2 TEXCOORD;         
            math::vec4 TANGENT;          

            math::ivec4 JOINTS;         
            math::vec4 WEIGHTS;   
        };

        struct GLBprimitive
        {
            std::vector<GLBvertex> vertices;
            std::vector<uint32_t> indices;

            uint32_t materialId = GLB_NOT_FOUND;
        };

        struct GLBmesh
        {
            std::vector<GLBprimitive> primitives;
        };
        
    }
  
    namespace animation 
    {

        enum class GLBinterpolation 
        {
            LINEAR, STEP, CUBICSPLINE
        };

        template<typename T>
        struct GLBframe 
        {
            float_t time = 0.f;
            
            T value;

            T inTangent;
            T outTangent;
        };

        template<typename T>
        struct GLBtrack 
        {
            uint32_t nodeIndex = GLB_NOT_FOUND;
            
            GLBinterpolation interpolation{};
            std::vector<GLBframe<T>> frames;
        };

        struct GLBanimation 
        {
            std::string name;
            float_t duration = 0.f;

            std::vector<GLBtrack<math::vec3>> translationTracks;
            std::vector<GLBtrack<math::quat>> rotationTracks;
            std::vector<GLBtrack<math::vec3>> scaleTracks;
        };

        struct GLBskin 
        {
            std::string name;
            std::vector<uint32_t> joints;
            std::vector<math::mat4> inversBindMatrices;
        };

        struct GLBnode 
        {
            std::string name;
            uint32_t parent = GLB_NOT_FOUND;

            uint32_t meshIndex = GLB_NOT_FOUND;
            uint32_t skinIndex = GLB_NOT_FOUND;

            math::vec3 translation{ 0,0,0 };
            math::quat rotation{ 0,0,0,1 };
            math::vec3 scale{ 1,1,1 };
        };
        
        
    }
    struct GLBscene 
    {
        std::vector<model_loader::GLBmesh> meshes;

        // MATERIALS + TEXTURES + PIXELS
        std::vector<material_loader::GLBmaterial> materials;
        std::vector<material_loader::GLBtexture> textures;
        std::vector<material_loader::GLBimage> images;

        // THE SKELETON & HIERARCHY
        std::vector<animation::GLBnode> nodes;

        // THE SKINNING DATA
        std::vector<animation::GLBskin> skins;

        // THE ANIMATION LIBRARY
        std::vector<animation::GLBanimation> animations;
    };
}