#pragma once
#include <nlohmann/json.hpp>
#include "glb_structs.hpp"
#include <span>

namespace lunar::glb
{
    enum GLBcomponent_type : uint32_t
    {
        BYTE = 5120,
        UNSIGNED_BYTE = 5121,
        SHORT = 5122,
        UNSIGNED_SHORT = 5123,
        UNSIGNED_INT = 5125,
        FLOAT = 5126
    };


    struct GLBcontext
    {
        const nlohmann::json& json;
        std::span<const std::byte> buffer;

        const auto& accessors() const { return json.at("accessors"); }
        const auto& bufferViews() const { return json.at("bufferViews"); }
        const auto& meshes() const { return json.at("meshes"); }
        const auto& materials() const { return json.at("materials"); }
    };

    struct GLBaccessor
    {
        uint32_t count;  // number of elements
        uint32_t componentSize; // sizeof(float), sizeof(uint16_t), etc
        uint32_t componentCount; // 1,2,3,4,16 (SCALAR/VEC2/VEC3/VEC4/MAT4)
        uint32_t byteOffset; // accessor offset
    };

    struct GLBbufferview
    {
        uint32_t byteLength, byteOffset, byteStride;
    };

    struct GLBstream
    {
        inline GLBstream(GLBaccessor a = GLBaccessor{}, GLBbufferview bv = GLBbufferview{}, uint32_t s = 0,
            const std::span<const std::byte>& b = std::span<const std::byte>{}) :
            accessor(a) , bufferView(bv), stride(s), buffer(b)
        {
        }

        GLBaccessor accessor;
        GLBbufferview bufferView;
        uint32_t stride;

        std::span<const std::byte> buffer;

        template<typename value_type>
        const value_type* get_ptr(uint32_t index, uint32_t count = 1) const
        {
            if (buffer.empty()) return nullptr;

            uint32_t base = bufferView.byteOffset + accessor.byteOffset;
            uint32_t offset = base + index * stride;
            if (offset + count * sizeof(value_type) > buffer.size()) return nullptr;
            
            const auto ptr = reinterpret_cast<const value_type*>(buffer.data() + offset);

            if (reinterpret_cast<uintptr_t>(ptr) % alignof(value_type) != 0)
                return nullptr;

            return ptr;
        }
    };

    inline bool is_unsigned(GLBcomponent_type t)
    {
        return t == UNSIGNED_BYTE ||
            t == UNSIGNED_SHORT ||
            t == UNSIGNED_INT;
    }

    inline const uint32_t type_len(const std::string_view& type)
    {
        if (type == "SCALAR") return 1;
        if (type == "VEC2")   return 2;
        if (type == "VEC3")   return 3;
        if (type == "VEC4")   return 4;
        if (type == "MAT4")   return 16;
        return 0;
    }

    inline const uint32_t size_of(uint32_t ct) {
        switch (static_cast<GLBcomponent_type>(ct)) {
        case BYTE:
        case UNSIGNED_BYTE:  return 1;
        case SHORT:
        case UNSIGNED_SHORT: return 2;
        case UNSIGNED_INT:   return 4;
        case FLOAT:          return 4;
        default:             return 0;
        }
    }

    inline uint32_t find_attr(const nlohmann::json& primitive_json, const std::string_view& name)
    {
        if (!primitive_json.contains("attributes"))
            return GLB_NOT_FOUND;

        const auto& attrs_json = primitive_json["attributes"];

        return attrs_json.value(name, GLB_NOT_FOUND);
    }

  
    inline GLBstream make_stream(const GLBcontext& ctx, uint32_t accessor_id)
    {
        if (accessor_id == GLB_NOT_FOUND) return { };

        const auto& accessor_json = ctx.accessors().at(accessor_id);

        GLBaccessor accessor;
        {
            accessor.componentCount = type_len(accessor_json["type"]);
            accessor.count = accessor_json["count"];
            accessor.componentSize = size_of(accessor_json["componentType"]);
            accessor.byteOffset = accessor_json.value("byteOffset", 0);
        }

        GLBbufferview buffer_view;
        {
            uint32_t bvIndex = accessor_json["bufferView"];
            const auto& bv_json = ctx.bufferViews().at(bvIndex);
            buffer_view.byteOffset = bv_json.value("byteOffset", 0);
            buffer_view.byteLength = bv_json["byteLength"];
            buffer_view.byteStride = bv_json.value("byteStride", 0);
        }

        uint32_t packed_stride = accessor.componentCount * accessor.componentSize;
        uint32_t final_stride = buffer_view.byteStride > 0 ? buffer_view.byteStride : packed_stride;

        return GLBstream(accessor, buffer_view, final_stride, ctx.buffer);
    }

    namespace material_loader 
    {

        GLBimage::GLBformat desired_format_for_image(uint32_t imageIndex, const GLBscene& scene)
        {
            GLBimage::GLBformat desired = GLBimage::GLBformat::rgba;

            for (auto& mat : scene.materials)
            {
                if (mat.baseColorTexture == imageIndex) return GLBimage::GLBformat::rgba;
                if (mat.normalTexture == imageIndex) return GLBimage::GLBformat::rgb; 
                if (mat.metallicRoughnessTexture == imageIndex) return GLBimage::GLBformat::rg;
                if (mat.occlusionTexture == imageIndex) return GLBimage::GLBformat::r; 
                if (mat.emissiveTexture == imageIndex) return GLBimage::GLBformat::rgb; 
            }

            return desired;
        }


        inline void resolve_textures(GLBscene& scene)
        {
            for (auto& tex : scene.textures)
            {
                if (tex.imageIndex != GLB_NOT_FOUND)
                    tex.image = &scene.images[tex.imageIndex];
                else tex.image = nullptr;
            }
            
        }

        inline void load_all_images(const GLBscene& scene, 
            const GLBcontext& ctx,
            std::vector<GLBimage>& images)
        {
            if (!ctx.json.contains("images")) return;
            const auto& images_json = ctx.json.at("images");
            const auto& bufferViews = ctx.bufferViews();

            images.resize(images_json.size());

            for (uint32_t i = 0; i < images_json.size(); ++i)
            {
                const auto& img = images_json[i];

                uint32_t bv = img["bufferView"];

                const auto& view = bufferViews[bv];

                uint32_t offset = view.value("byteOffset", 0);
                uint32_t length = view.value("byteLength", 0);

                images[i] = std::move(GLBimage(&ctx.buffer[offset], length, desired_format_for_image(i, scene)));
            }
        }

        inline void load_textures(const GLBcontext& ctx,
            std::vector<GLBtexture>& textures)
        {
            if (!ctx.json.contains("textures")) return;

            const auto& tex_json = ctx.json["textures"];
            textures.resize(tex_json.size());

            for (uint32_t i = 0; i < tex_json.size(); i++)
            {
                const auto& t = tex_json[i];

                GLBtexture tex;
                tex.imageIndex = t["source"];

                if (t.contains("sampler"))
                    tex.samplerIndex = t["sampler"];
                else
                    tex.samplerIndex = GLB_NOT_FOUND;

                textures[i] = tex;
            }
        }

        inline void load_material(
            const GLBcontext& ctx,
            const nlohmann::json& primitive_json,
            GLBmaterial& material)
        {
            if (!primitive_json.contains("material")) return;

            uint32_t material_id = primitive_json["material"];
            const auto& mat = ctx.materials().at(material_id);

            if (mat.contains("pbrMetallicRoughness"))
            {
                const auto& pbr = mat["pbrMetallicRoughness"];

                material.metallicFactor = pbr.value("metallicFactor", 0.0f);
                material.roughnessFactor = pbr.value("roughnessFactor", 0.5f);
                material.baseColorFactor = pbr.value("baseColorFactor", std::array<float_t, 4>{1.f, 1.f, 1.f, 1.f});

                if (pbr.contains("baseColorTexture"))
                    material.baseColorTexture = pbr["baseColorTexture"]["index"];

                if (pbr.contains("metallicRoughnessTexture"))
                    material.metallicRoughnessTexture = pbr["metallicRoughnessTexture"]["index"];
            }

            if (mat.contains("normalTexture")) 
            {
                const auto& normal = mat["normalTexture"];
                material.normalScale = normal.value("scale", 1.0f);
                material.normalTexture = normal["index"];
            }
            
            if (mat.contains("occlusionTexture"))
            {
                const auto& occ = mat["occlusionTexture"];
                material.occlusionTexture = occ["index"];
                material.occlusionStrength = occ.value("strength", 1.0f);
            }

            std::string alpha_mode = mat.value("alphaMode", "OPAQUE");
            if (alpha_mode == "MASK") 
            {
                material.alphaMode = GLBmaterial::GLBalphaMode::MASK;
                material.alphaCutoff = mat.value("alphaCutoff", 0.5f);
            }
            else if (alpha_mode == "BLEND") 
            {
                material.alphaMode = GLBmaterial::GLBalphaMode::BLEND;
            }
            else 
            {
                material.alphaMode = GLBmaterial::GLBalphaMode::OPAQUE;
            }

            material.emissiveFactor = mat.value("emissiveFactor", std::array<float_t, 3>{0.0f, 0.f, 0.f});

            if (mat.contains("emissiveTexture"))
                material.emissiveTexture = mat["emissiveTexture"]["index"];

            material.doubleSided = mat.value("doubleSided", false);
            
        }

    }

    namespace model_loader {
       

        inline void load_vertices(const GLBcontext& ctx,
            const nlohmann::json& primitive_json, GLBprimitive& primitive)
        {
            uint32_t pos_id = find_attr(primitive_json, "POSITION");
            uint32_t norm_id = find_attr(primitive_json, "NORMAL");
            uint32_t uv_id = find_attr(primitive_json, "TEXCOORD_0");
            uint32_t tang_id = find_attr(primitive_json, "TANGENT");
            uint32_t joint_id = find_attr(primitive_json, "JOINTS_0");
            uint32_t weight_id = find_attr(primitive_json, "WEIGHTS_0");

            if (pos_id == GLB_NOT_FOUND) return;

            auto posStream = make_stream(ctx, pos_id);

            auto normStream = (norm_id != GLB_NOT_FOUND) ?
                make_stream(ctx, norm_id) : GLBstream{};
            auto uvStream = (uv_id != GLB_NOT_FOUND) ?
                make_stream(ctx, uv_id) : GLBstream{};
            auto tangStream = (tang_id != GLB_NOT_FOUND) ?
                make_stream(ctx, tang_id) : GLBstream{};
            auto jointStream = (joint_id != GLB_NOT_FOUND) ?
                make_stream(ctx, joint_id) : GLBstream{};
            auto weightStream = (weight_id != GLB_NOT_FOUND) ?
                make_stream(ctx, weight_id) : GLBstream{};

            primitive.vertices.resize(posStream.accessor.count);

            for (uint32_t vi = 0; vi < posStream.accessor.count; ++vi)
            {
                GLBvertex vertex;

                vertex.POSITION = math::vec3(posStream.get_ptr<float_t>(vi, 3));

                if (!normStream.buffer.empty()) 
                {
                    if(auto norm = normStream.get_ptr<float_t>(vi, 3))
                        vertex.NORMAL = math::vec3(norm);
					else vertex.NORMAL = math::vec3(0.f);
                }
                if (!uvStream.buffer.empty())
                {
                    if(auto uv = uvStream.get_ptr<float_t>(vi, 2))
                        vertex.TEXCOORD = math::vec2(uv);
                    else
                    {
                        LOG(GLB_UNKNOWN_TEXCOORD_TYPE) << "Line: 338\n";
                        vertex.TEXCOORD = math::vec2(0.f);
                    }
                }
                if (!tangStream.buffer.empty()) 
                {
                    if (auto tp = tangStream.get_ptr<float_t>(vi, 4))
                        vertex.TANGENT = math::vec4(tp);
                    else 
                    {
                        LOG(GLB_UNKNOWN_TANGENT_TYPE) << "Line: 348\n";
                        vertex.TANGENT = math::vec4(0.f, 0.f, 0.f, 1.f); 
                    }
                }
                else 
                {
                    // empty tangent
                }
                if (!weightStream.buffer.empty())
                {
                    if (weightStream.accessor.componentSize == 2) // UNSIGNED_SHORT
                    {
                        auto wp = weightStream.get_ptr<uint16_t>(vi, 4);
                        if (wp) vertex.WEIGHTS = math::vec4(
                            wp[0] / 65535.0f,
                            wp[1] / 65535.0f,
                            wp[2] / 65535.0f,
                            wp[3] / 65535.0f
                        );
                    }
                    else if (weightStream.accessor.componentSize == 4) // FLOAT
                    {
                        auto wp = weightStream.get_ptr<float_t>(vi, 4);
                        if (wp) vertex.WEIGHTS = math::vec4(wp);
                    }
                }
                if (!jointStream.buffer.empty())
                {
                    if (jointStream.accessor.componentSize == 1) // UNSIGNED_BYTE
                    {
                        auto pv = jointStream.get_ptr<uint8_t>(vi, 4);
                        if (pv)
                            vertex.JOINTS = math::ivec4(pv[0], pv[1], pv[2], pv[3]);
                        else vertex.JOINTS = math::ivec4(1);
                    }
                    else if (jointStream.accessor.componentSize == 2) // UNSIGNED_SHORT
                    {
                        auto pv = jointStream.get_ptr<uint16_t>(vi, 4);
                        if(pv)
                            vertex.JOINTS = math::ivec4(pv[0], pv[1], pv[2], pv[3]);
						else vertex.JOINTS = math::ivec4(1);
                    }
                }
                primitive.vertices[vi] = std::move(vertex);
            }
        }

        inline void load_indices(const GLBcontext& ctx,
            const nlohmann::json& primitive_json, GLBprimitive& primitive)
        {
            if (!primitive_json.contains("indices")) return;
            uint32_t indices_id = primitive_json["indices"];

            GLBstream indicesStream = make_stream(ctx, indices_id);

            if (indicesStream.buffer.empty()) return;

            primitive.indices.resize(indicesStream.accessor.count);
            for (uint32_t i = 0; i < indicesStream.accessor.count; ++i)
            {
                uint32_t index_value = 0;

                if (!indicesStream.buffer.empty())
                {
                    if (indicesStream.accessor.componentSize == 1) // UNSIGNED_BYTE
                    {
                        if(auto ip = indicesStream.get_ptr<uint8_t>(i))
                            index_value = static_cast<uint32_t>(*ip);
                    }
                    else if (indicesStream.accessor.componentSize == 2) // UNSIGNED_SHORT
                    {
                        if(auto ip = indicesStream.get_ptr<uint16_t>(i))
                            index_value = static_cast<uint32_t>(*ip);
                    }
                    else if (indicesStream.accessor.componentSize == 4) // UNSIGNED_INT
                    {
                        if(auto ip = indicesStream.get_ptr<uint32_t>(i))
                            index_value = *ip;
                    }
                }

                primitive.indices[i] = index_value;
            }

        }
    }


    namespace animation
    {
        struct GLBchannel 
        {
            uint32_t sampler = 0;
            uint32_t node = 0;
            std::string path;
        };

        struct GLBsampler {
            std::vector<float_t> times;
            // For LINEAR / STEP
            std::vector<math::vec4> values;
            // For CUBICSPLINE
            std::vector<math::vec4> inTangents;
            std::vector<math::vec4> outTangents;
            GLBinterpolation interpolation = GLBinterpolation::LINEAR;
        };

        inline GLBinterpolation parse_interpolation(const std::string_view& interpolation)
        {
            if (interpolation.empty())
                return GLBinterpolation::LINEAR;

            switch (interpolation[0])
            {
                case 'L': return GLBinterpolation::LINEAR;
                case 'S': return GLBinterpolation::STEP;
                case 'C': return GLBinterpolation::CUBICSPLINE;
                default:  return GLBinterpolation::LINEAR;
            }
        }

        template<typename T>
        inline GLBtrack<T> make_track(
            uint32_t node, const GLBsampler& sampler)
        {
            GLBtrack<T> track;
            track.nodeIndex = node;
            track.interpolation = sampler.interpolation;

            uint32_t keyCount = static_cast<uint32_t>(sampler.times.size());

            track.frames.resize(keyCount);

            for (uint32_t i = 0; i < keyCount; ++i)
            {
                GLBframe<T> frame;
                frame.time = sampler.times[i];

                frame.value = sampler.values[i];

                if (sampler.interpolation == GLBinterpolation::CUBICSPLINE) 
                {
                    frame.inTangent = sampler.inTangents[i];
                    frame.outTangent = sampler.outTangents[i];
                }
                track.frames[i] = frame;
            }

            return track;
        }

        inline void load_nodes(const GLBcontext& ctx,
            std::vector<GLBnode>& nodes)
        {
            if (!ctx.json.contains("nodes")) return;

            const auto& nodes_json = ctx.json["nodes"];
            nodes.resize(nodes_json.size());

            for (uint32_t i = 0; i < static_cast<uint32_t>(nodes_json.size()); ++i)
            {
                const auto& node_json = nodes_json[i];

                GLBnode& node = nodes[i];

                node.name = node_json.value("name", std::string("UNKNOWN_NODE") +  std::to_string(i));
                node.meshIndex = node_json.value("mesh", GLB_NOT_FOUND);
                node.skinIndex = node_json.value("skin", GLB_NOT_FOUND);
               
               
                if (node_json.contains("matrix"))
                {
                    const auto& mat = node_json["matrix"].get<std::array<float_t, 16>>();
                    math::mat4 m(mat);

                    math::vec3 t;
                    math::quat r;
                    math::vec3 s;

                    decompose(m, t, r, s);

                    node.translation = t;
                    node.rotation = r;
                    node.scale = s;
                }
                else
                {
                    node.translation = node_json.value("translation", std::array<float_t, 3>{0, 0, 0});
                    node.rotation = node_json.value("rotation", std::array<float_t, 4>{0, 0, 0, 1});
                    node.scale = node_json.value("scale", std::array<float_t, 3>{1, 1, 1});
                }
            }

            for (uint32_t i = 0; i < static_cast<uint32_t>(nodes_json.size()); ++i)
            {
                const auto& node_json = nodes_json[i];

                if (!node_json.contains("children")) continue;

                for (auto child_index : node_json["children"])
                {
                    if (child_index < nodes.size())
                    {
                        nodes[child_index].parent = i;
                    }
                }
            }
        }

        inline void load_skins(const GLBcontext& ctx, std::vector<GLBskin>& skins)
        {
            if (!ctx.json.contains("skins")) return;

            const auto& skins_json = ctx.json["skins"];
            skins.reserve(skins_json.size());
            for (const auto& skin_json : skins_json)
            {
                GLBskin skin;
                skin.name = skin_json.value("name", "UNKNOWN_SKIN");
                skin.joints = skin_json["joints"].get<std::vector<uint32_t>>();

                if (skin_json.contains("inverseBindMatrices"))
                {
                    uint32_t invmatrix_id = skin_json["inverseBindMatrices"];

                    auto attr = make_stream(ctx, invmatrix_id);

                    uint32_t count = attr.accessor.count;
                    skin.inversBindMatrices.resize(count);

                    for (uint32_t i = 0; i < count; ++i)
                    {
                        const float_t* m = attr.get_ptr<float_t>(i, 16);

                        if (!m)
                        {
                            continue;
                        }

                        skin.inversBindMatrices[i] = math::mat4(m);
                    }
                }

                skins.push_back(std::move(skin));
            }
        }

        inline void load_animations(const GLBcontext& ctx, std::vector<GLBanimation>& animations)
        {
            if (!ctx.json.contains("animations")) return;

            const auto& animations_json = ctx.json["animations"];

            animations.reserve(animations_json.size());

            uint32_t animIndex = 0;
            for (const auto& anim_json : animations_json)
            {
                GLBanimation anim;
                anim.name = anim_json.value("name", std::string("UNKNOWN_ANIMATION") + std::to_string(animIndex++));

                std::vector<GLBsampler> samplers;
                float_t duration = 0.0f;

                for (const auto& sampler_json : anim_json["samplers"])
                {
                    GLBsampler s;
                    s.interpolation = parse_interpolation(sampler_json.value("interpolation", "LINEAR"));

                    uint32_t inputAccessor = sampler_json["input"];
                    uint32_t outputAccessor = sampler_json["output"];

                    auto input = make_stream(ctx, inputAccessor);
                    auto output = make_stream(ctx, outputAccessor);

                    uint32_t count = input.accessor.count;
                    uint32_t comps = output.accessor.componentCount;

                    for (uint32_t i = 0; i < count; ++i)
                    {
                        const float_t* t = input.get_ptr<float_t>(i);
                        if (!t) continue;
                        s.times.push_back(*t);

                        if (*t > duration)
                            duration = *t;

                        if (s.interpolation == GLBinterpolation::CUBICSPLINE)
                        {
                            // CUBICSPLINE = [in, value, out]
                            const float_t* base = output.get_ptr<float_t>(i * 3, comps * 3);

                            s.inTangents.emplace_back(base + 0 * comps);
                            s.values.emplace_back(base + 1 * comps);
                            s.outTangents.emplace_back(base + 2 * comps);
                        }
                        else
                        {
                            // LINEAR or STEP
                            const float_t* v = output.get_ptr<float_t>(i, comps);
                            s.values.emplace_back(v);
                        }
                    }

                    samplers.push_back(std::move(s));
                }


                anim.duration = duration;
                std::vector<GLBchannel> channels;

                for (const auto& channel_json : anim_json["channels"])
                {
                    GLBchannel c;
                    c.sampler = channel_json["sampler"];
                    c.node = channel_json["target"]["node"];
                    c.path = channel_json["target"]["path"];
                    channels.push_back(c);
                }

                for (const auto& c : channels)
                {
                    const auto& s = samplers[c.sampler];

                    if (c.path == "translation")
                    {
                        auto track = make_track<math::vec3>(c.node, s);
                        
                        anim.translationTracks.push_back(std::move(track));
                    }

                    else if (c.path == "rotation")
                    {
                        auto track = make_track<math::quat>(c.node, s);

                        anim.rotationTracks.push_back(std::move(track));
                    }

                    else if (c.path == "scale")
                    {
                        auto track = make_track<math::vec3>(c.node, s);

                        anim.scaleTracks.push_back(std::move(track));
                    }
                }

                animations.push_back(std::move(anim));
            }
        }
        
        inline void load_animation_model(const GLBcontext& ctx, std::vector<GLBnode>& nodes, std::vector<GLBskin>& skins, 
            std::vector<GLBanimation>& animations)
        {         
            load_nodes(ctx, nodes);
            load_skins(ctx, skins);
            load_animations(ctx, animations);
        }
      

        
    }


    inline GLBscene load_scene(const std::string_view& json_str,
        const std::byte* buffer, const uint32_t buffer_size)
    {
        GLBscene scene;
        
        auto& meshes = scene.meshes;

        auto json = nlohmann::json::parse(json_str);

        if (!json.contains("meshes"))
        {
            LOG(GLB_JSON) << "ERROR WHILE PARSING THE JSON, THERE IS NO MESHES" << LOG_ENDL;
            return scene;
        }

        GLBcontext ctx{ json, std::span<const std::byte>(buffer, buffer_size) };
        material_loader::load_textures(ctx, scene.textures);

        const auto& meshes_json = json.at("meshes");
        meshes.reserve(meshes_json.size());
        for (const auto& mesh_json : meshes_json)
        {
            model_loader::GLBmesh mesh;
            
            if (!mesh_json.contains("primitives"))
            {
                LOG(GLB_JSON) << "ERROR WHILE PARSING MESH" << LOG_ENDL;
                return scene;
            }

            const auto& primitives_json = mesh_json["primitives"];
            mesh.primitives.resize(primitives_json.size());
            for (uint32_t i = 0; i < static_cast<uint32_t>(primitives_json.size()); ++i)
            {
                material_loader::GLBmaterial material;
                model_loader::GLBprimitive primitive;
                model_loader::load_vertices(ctx, primitives_json[i], primitive);
                model_loader::load_indices(ctx, primitives_json[i], primitive);
                uint32_t materialIndex = scene.materials.size();

                material_loader::load_material(ctx, primitives_json[i], material);
                primitive.materialId = materialIndex;
                mesh.primitives[i] = primitive;
                scene.materials.push_back(std::move(material));
            }

            meshes.push_back(std::move(mesh));
        }
        material_loader::load_all_images(scene, ctx, scene.images);
        material_loader::resolve_textures(scene);

        animation::load_animation_model(ctx, scene.nodes, scene.skins, scene.animations);
        return scene;
    }


}