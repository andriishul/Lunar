#pragma once
#include <GlfwWindow.hpp>

class GlfwContex
{
public:
	static void init();
	static int terminate();
	static const void* getprocaddr();
private:
	static void onError(int errorCode, const char* description);
private:
	static GlfwWindow* m_current;
};
