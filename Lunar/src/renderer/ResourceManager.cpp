#include "ResourceManager.hpp"
#include "ResourceManager.hpp"
#include "ResourceManager.hpp"

namespace lunar
{
    struct ResourceManager::Impl
    {
        using ScopedTexture= std::unique_ptr<BindlessTexture>;
        using ScopedVertexBuffer = std::unique_ptr<VertexBuffer>;
        using ScopedIndexBuffer = std::unique_ptr<IndexBuffer>;
        using ScopedVertexArray = std::unique_ptr<VertexArray>;
        using ScopedShader = std::unique_ptr<ShaderProgram>;
        using ScopedShaderStorageBuffer = std::unique_ptr<ShaderStorageBuffer>;
        using ScopedUniformBuffer = std::unique_ptr<UniformBuffer>;

        std::vector<ScopedTexture> textureArray;

        std::unordered_map<std::string, ScopedShader> shaders;
        std::unordered_map<std::string, ScopedShaderStorageBuffer> shaderStorageBuffers;
        std::unordered_map<std::string, ScopedUniformBuffer> uniformBuffers;

        std::vector<ScopedVertexBuffer> vertexBuffers;
        std::vector<ScopedIndexBuffer> indexBuffers;
        std::vector<ScopedVertexArray> vertexArrays;

        std::unordered_map<handle_type, std::pair<handle_type, handle_type>> vaoDependencies;
    };

    template<typename T>
    static inline bool is_valid(handle_type h, const std::vector<T>& container) {
        return h < container.size() && container[h] != nullptr;
    }

    ResourceManager::ResourceManager(IGraphicsContext& gfx) : m_gfx(gfx), m_impl(new Impl) {}

    ResourceManager::~ResourceManager() = default;

    bool ResourceManager::create_shader(const std::string& name, const std::string& vertPath, const std::string& fragPath)
    {
        if(m_impl->shaders.contains(name))
			return false;

        ShaderProgram* shader = m_gfx.createShaderProgram();
        
        shader->add_vertex_from_file(vertPath);
        shader->add_fragment_from_file(fragPath);
        if (!shader->link())
        {
            delete shader;
            return false;
        }
        m_impl->shaders.emplace(name, shader);
        return true;
    }

    uint64_t ResourceManager::create_texture_handle(const TextureSource& src)
    {
        const auto& rv = m_impl->textureArray.emplace_back(m_gfx.createTexture(src));
        return rv->get_handle();
    }

    bool ResourceManager::destroy_texture_handle(const uint64_t hTexture)
    {
        if (!hTexture) return true;

        auto beg = m_impl->textureArray.cbegin();
        auto end = m_impl->textureArray.cend();
        auto it = std::find_if(beg, end, 
            [hTexture]
            (const Impl::ScopedTexture& texture) 
            {
                return texture->get_handle() == hTexture; 
            });

        if (it == end) return false;

        m_impl->textureArray.erase(it);

        return true;
    }

    bool ResourceManager::create_uniform_buffer(const std::string& name, uint32_t size)
    {
        bool alreadyExists = m_impl->uniformBuffers.contains(name);
        if (!alreadyExists)
            m_impl->uniformBuffers.emplace(name, m_gfx.allocateUniformBuffer(size));
        return !alreadyExists;
    }

    bool ResourceManager::create_shader_storage_buffer(const std::string& name, uint32_t size)
    {
        bool alreadyExists = m_impl->shaderStorageBuffers.contains(name);
        if (!alreadyExists)
            m_impl->shaderStorageBuffers.emplace(name, m_gfx.allocateShaderStorageBuffer(size));
        return !alreadyExists;
    }

    bool ResourceManager::destroy_vertex_array_handle(handle_type hvao)
    {
        if (!is_valid(hvao, m_impl->vertexArrays)) return false;

        auto it = m_impl->vaoDependencies.find(hvao);
        if (it != m_impl->vaoDependencies.end())
        {
            auto [hvbo, hibo] = it->second;

            if (is_valid(hvbo, m_impl->vertexBuffers))
                m_impl->vertexBuffers[hvbo].reset();

            if (hibo != INVALID_HANDLE && is_valid(hibo, m_impl->indexBuffers))
                m_impl->indexBuffers[hibo].reset();

            m_impl->vaoDependencies.erase(it);
        }

        m_impl->vertexArrays[hvao].reset();

        return true;
    }

    UniformBuffer* ResourceManager::get_uniform_buffer(const std::string& name) const
    {
        const auto end = m_impl->uniformBuffers.cend();
        const auto it = m_impl->uniformBuffers.find(name);

        if (it != end)
            return it->second.get();

        return nullptr;
    }

    ShaderStorageBuffer* ResourceManager::get_shader_storage_buffer(const std::string& name) const
    {
        const auto end = m_impl->shaderStorageBuffers.cend();
        const auto it = m_impl->shaderStorageBuffers.find(name);

        if (it != end)
            return it->second.get();

        return nullptr;
    }

    handle_type ResourceManager::create_vertex_buffer_handle(const std::byte* data, uint32_t size)
    {
        handle_type h = (handle_type)m_impl->vertexBuffers.size();
        m_impl->vertexBuffers.emplace_back(m_gfx.allocateVertexBuffer(data, size));
        return h;
    }

    handle_type ResourceManager::create_index_buffer_handle(const uint32_t* indices, uint32_t size)
    {
        handle_type h = (handle_type)m_impl->indexBuffers.size();
        m_impl->indexBuffers.emplace_back(m_gfx.allocateIndexBuffer(indices, size));
        return h;
    }

    handle_type ResourceManager::create_vertex_array_handle(const MemoryLayout& layout, handle_type hvbo, handle_type hibo)
    {
        if (!is_valid(hvbo, m_impl->vertexBuffers)) return INVALID_HANDLE;

        handle_type hvao = (handle_type)m_impl->vertexArrays.size();
        VertexArray* vao = m_gfx.genVertexArray();

        vao->add_vertices(m_impl->vertexBuffers[hvbo].get(), layout);
        if (hibo != INVALID_HANDLE && is_valid(hibo, m_impl->indexBuffers)) 
            vao->add_indices(m_impl->indexBuffers[hibo].get());
        
        m_impl->vertexArrays.emplace_back(vao);

        m_impl->vaoDependencies[hvao] = { hvbo, hibo };
        return hvao;
    }

    VertexArray* ResourceManager::get_vertex_array(handle_type h) const 
    {
        return is_valid(h, m_impl->vertexArrays) ? m_impl->vertexArrays[h].get() : nullptr;
    }

    ShaderProgram* ResourceManager::get_shader(const std::string& name) const
    {
        const auto end = m_impl->shaders.cend();
        const auto it = m_impl->shaders.find(name);
        if (it != end)
        {
            return it->second.get();
        }
        return nullptr;
    }
}