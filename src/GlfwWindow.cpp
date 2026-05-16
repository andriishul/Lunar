#include "GlfwWindow.hpp"
#include <GLFW/glfw3.h>

GlfwWindow::GlfwWindow(uint32_t width, uint32_t height, const std::string& title)
: m_handle(glfwCreateWindow(width, height, title.c_str(), 0, 0))
{
	glfwMakeContextCurrent((GLFWwindow*)m_handle);
	m_events = new GLFWEvents(m_handle);
}

GlfwWindow::~GlfwWindow()
{
	glfwDestroyWindow((GLFWwindow*)m_handle);
	delete m_events;
}

void GlfwWindow::setVSync(bool status)
{
	glfwSwapInterval(status);
}

void GlfwWindow::swapBuffers() const
{
	glfwSwapBuffers((GLFWwindow*)m_handle);
}

void GlfwWindow::pollEvents() const
{
	glfwPollEvents();
}

void GlfwWindow::setTitle(const std::string& title) const
{
	glfwSetWindowTitle((GLFWwindow*)m_handle, title.c_str());
}

void GlfwWindow::setSize(uint32_t width, uint32_t height) const
{
	glfwSetWindowSize((GLFWwindow*)m_handle, width, height);
}

const std::pair<uint32_t, uint32_t> GlfwWindow::getSize() const
{
	int w = 0, h = 0;
	glfwGetWindowSize((GLFWwindow*)m_handle, &w, &h);
	return std::make_pair(w, h);
}

bool GlfwWindow::is_running() const
{
	return !glfwWindowShouldClose((GLFWwindow*)m_handle);
}
