#include "GlfwEvents.hpp"
#include <glfw/glfw3.h>

GLFWEvents::GLFWEvents(const void* handle)
{
    GLFWwindow* windowHandle = static_cast<GLFWwindow*>(const_cast<void*>(handle));
    glfwSetWindowUserPointer(windowHandle, this);

    // 1. Window Focus
    glfwSetWindowFocusCallback(windowHandle, [](GLFWwindow* w, int focused)
        {
            IEvents* events = static_cast<IEvents*>(glfwGetWindowUserPointer(w));
            auto& handler = events->onWindowFocus();
            if (handler) handler();
        });

    // 2. Framebuffer Resize
    glfwSetFramebufferSizeCallback(windowHandle, [](GLFWwindow* w, int width, int height)
        {
            IEvents* events = static_cast<IEvents*>(glfwGetWindowUserPointer(w));
            auto& handler = events->onFramebufferResize();

            if (handler) handler(static_cast<float>(width), static_cast<float>(height));
        });

    // 3. Scroll
    glfwSetScrollCallback(windowHandle, [](GLFWwindow* w, double xoffset, double yoffset)
        {
            IEvents* events = static_cast<IEvents*>(glfwGetWindowUserPointer(w));
            auto& handler = events->onScroll();
            if (handler) handler(static_cast<float>(xoffset), static_cast<float>(yoffset));
        });

    // 4. Cursor Position
    glfwSetCursorPosCallback(windowHandle, [](GLFWwindow* window, double xpos, double ypos)
        {
            IEvents* events = static_cast<IEvents*>(glfwGetWindowUserPointer(window));
            auto& handler = events->onCursorPos();
            if (handler) handler(static_cast<float>(xpos), static_cast<float>(ypos));
        });

    // 5. Key Callback
    glfwSetKeyCallback(windowHandle, [](GLFWwindow* w, int key, int scancode, int action, int mods)
        {
            IEvents* events = static_cast<IEvents*>(glfwGetWindowUserPointer(w));
            auto& handler = events->onKey();
            if (handler) handler(key, action, mods);
        });

    // 6. Mouse Button Callback
    glfwSetMouseButtonCallback(windowHandle, [](GLFWwindow* w, int button, int action, int mods)
        {
            IEvents* events = static_cast<IEvents*>(glfwGetWindowUserPointer(w));
            auto& handler = events->onMouseButton();
            if (handler) handler(button, action, mods);
        });
}