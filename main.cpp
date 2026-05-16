#include "GlfwContex.hpp"
#include "GlfwWindow.hpp"
#include <engine/Engine.hpp>

#include <renderer/Scene.hpp>

namespace lunar { 

class SampleScene : public Scene
{
public:
    virtual void init(AssetManager& assets) override
    {
        assets.LoadGLB("world", "assets/Nature.glb");
        assets.LoadGLB("kung_fu_fox", "assets/crimson_fang_the_kung_fu_fox.glb");
        assets.LoadGLB("trex", "assets/animated_t-rex.glb");

        Entity world = Entity::create("world", assets);
        Entity kung_fu_fox = Entity::create("kung_fu_fox", assets);
        Entity trex = Entity::create("trex", assets);

        trex.transform.setPosition(math::vec3(0.5f, -0.055f, 0.5));
        trex.transform.setScale(math::vec3(0.15f));

        kung_fu_fox.transform.setPosition(math::vec3(-0.046f, -0.055, -0.075));
        kung_fu_fox.transform.setScale(math::vec3(0.5f));

        const auto running = assets.GetAnimation(*kung_fu_fox.get_model(), "Run.001");
        const auto action = assets.GetAnimation(*trex.get_model(), "Armature|ArmatureAction");

        if(running)
            kung_fu_fox.play(*running);
        if (action)
            trex.play(*action);

        m_entities.push_back(world);
        m_entities.push_back(kung_fu_fox);
        m_entities.push_back(trex);
    }
};
}
int main()
{
    GlfwContex::init();
    {  
        GlfwWindow window(800, 600, "Lunar");
        window.setVSync(true);

        const auto [w, h] = window.getSize();
        lunar::Engine engine;
        engine.init(window.getEvents(), w, h, GlfwContex::getprocaddr());
        {
            lunar::SampleScene scene1;
            engine.setActiveScene(scene1);

            while (window.is_running())
            {
                window.pollEvents();
                engine.update(0.016f);
                engine.render();
                window.swapBuffers();
            }
        }
    }
    return GlfwContex::terminate();
}