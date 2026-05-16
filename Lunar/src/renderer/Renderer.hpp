#pragma once
#include "Entity.hpp"
#include "ResourceManager.hpp"

namespace lunar {

    class LUNAR_EXPORT Renderer
    {
    public:
        Renderer(ResourceManager& rm);
        ~Renderer();

        void init();

        void begin();
        void submit(const Entity& entity);
        void end(IGraphicsContext& gfx);
    private:
        void flush(IGraphicsContext& gfx);
    private:
        struct Impl;
        std::unique_ptr<Impl> m_impl;
		ResourceManager& m_rm;
    };
}	