#include "Renderer.hpp"
#include "FrameBuilder.hpp"
#include "RendererUploader.hpp"
#include "SceneCollector.hpp"
#include <unordered_map>

namespace lunar
{
    struct Renderer::Impl
    {
        SceneCollector m_sceneCollector;
        FrameBuilder m_frameBuilder;
        RendererUploader m_Uploader;

        struct IndexedBatch
        {
            std::vector<uint32_t> counts;
            std::vector<void*> offsets;
            std::vector<int32_t>  baseVertices;

            void insert(uint32_t count, uint32_t offset, int32_t baseVertex)
            {
                counts.push_back(count);
                offsets.push_back((void*)offset);
                baseVertices.push_back(baseVertex);
            }

            void draw(IGraphicsContext& gfx)
            {
                if (counts.empty()) return;

                gfx.drawIndexedMulti(
                    counts.data(),
                    offsets.data(),
                    baseVertices.data(),
                    static_cast<uint32_t>(counts.size())
                );
            }

            void clear()
            {
                counts.clear();
                offsets.clear();
                baseVertices.clear();
            }

            bool empty() const { return counts.empty(); }
        };

        struct ArrayBatch
        {
            std::vector<uint32_t> firsts;
            std::vector<uint32_t> counts;

            void insert(uint32_t first, uint32_t count)
            {
                firsts.push_back(first);
                counts.push_back(count);
            }

            void draw(IGraphicsContext& gfx)
            {
                if (counts.empty()) return;

                gfx.drawArraysMulti(
                    counts.data(),
                    firsts.data(),
                    static_cast<uint32_t>(counts.size())
                );
            }

            void clear()
            {
                firsts.clear();
                counts.clear();
            }

            bool empty() const { return counts.empty(); }
        };

        struct DrawBatch
        {
            VertexArray* vao = nullptr;
            IndexedBatch indexed;
            ArrayBatch arrays;
            
            int32_t instanceBase = 0;
            void clear()
            {
                indexed.clear();
                arrays.clear();
                instanceBase = 0;
            }

            void draw(IGraphicsContext& gfx)
            {
                if (!vao) return;

                vao->bind();

                if (!indexed.empty())
                    indexed.draw(gfx);

                if (!arrays.empty())
                    arrays.draw(gfx);

                vao->unbind();
            }
        };

        std::unordered_map<VertexArray*, DrawBatch> m_Batches;
    };

    Renderer::~Renderer() = default;

    Renderer::Renderer(ResourceManager& rm)
        : m_impl(std::make_unique<Renderer::Impl>()),
        m_rm(rm)
    {
    }

    void Renderer::init()
    {
        m_impl->m_Uploader.preAlloc(m_rm);
    }

    void Renderer::begin()
    {
        m_impl->m_frameBuilder.clear();
        m_impl->m_sceneCollector.clear();
        for (auto& [vao, batch] : m_impl->m_Batches)
            batch.clear();
    }

    void Renderer::submit(const Entity& entity)
    {
        m_impl->m_frameBuilder.process(entity);
        m_impl->m_sceneCollector.insert(entity);
    }

    void Renderer::end(IGraphicsContext& gfx)
    {
        int32_t globalInstanceIndex = 0;
        for (const Entity* e : m_impl->m_sceneCollector.entities())
        {
            if (e->empty()) continue;

            const Model& model = *((*e).get_model());

            auto vao = m_rm.get_vertex_array(model.hVAO);
            auto& batch = m_impl->m_Batches[vao];
            batch.vao = vao;

            if (batch.indexed.empty() && batch.arrays.empty())
                batch.instanceBase = globalInstanceIndex;

            for (const MeshRange& mesh : model.meshes)
            {
                if (mesh.isIndexed())
                {
                    batch.indexed.insert(
                        mesh.indexCount,
                        mesh.indexOffset * sizeof(uint32_t),
                        mesh.vertexOffset
                    );
                }
                else
                {
                    batch.arrays.insert(
                        mesh.vertexOffset,
                        mesh.vertexCount
                    );

                }
                globalInstanceIndex++;
            }
        }

        flush(gfx);
    }


    void Renderer::flush(IGraphicsContext& gfx)
    {
        auto& uploader = m_impl->m_Uploader;

        uploader.upload(m_impl->m_frameBuilder);
        uploader.bind();

        for (auto& [vao, batch] : m_impl->m_Batches)
        {
            uploader.upload(batch.instanceBase);
            batch.draw(gfx);
        }
    }
}