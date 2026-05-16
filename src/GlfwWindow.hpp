#pragma once
#include "GlfwEvents.hpp"
#include <string>

class GlfwWindow
{
public:
	GlfwWindow(uint32_t width, uint32_t height, const std::string& title);
	~GlfwWindow();
	
	void setVSync(bool status);

	void swapBuffers() const;
	void pollEvents() const;

	void setTitle(const std::string& title) const;
	void setSize(uint32_t width, uint32_t height) const;
	
	const std::pair<uint32_t, uint32_t> getSize() const;

	bool is_running() const;
	GLFWEvents& getEvents() const { return *m_events; }
	const void* getNativeHandle() const { return m_handle; }
private:
	GLFWEvents* m_events;
	const void* m_handle;
};