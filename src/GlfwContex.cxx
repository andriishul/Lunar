#include "GlfwContex.hpp"
#include <GLFW/glfw3.h>
#include <iostream>

GlfwWindow* GlfwContex::m_current = nullptr;

void GlfwContex::init()
{
	glfwInit();
	glfwSetErrorCallback(&GlfwContex::onError);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

}

int GlfwContex::terminate()
{
	glfwTerminate();

	return getchar(); 
}

const void* GlfwContex::getprocaddr()
{
	return glfwGetProcAddress;
}

void GlfwContex::onError(int errorCode, const char* description)
{
	LOG(GLFW) << "error: " << description << " (code: " << errorCode << ")" << LOG_ENDL;
}