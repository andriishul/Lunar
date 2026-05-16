cmake_minimum_required(VERSION 3.18)
project(Lunar LANGUAGES CXX)


set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_ARCHIVE_OUTPUT_DIRECTORY})

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/thirdparty/glad/cmake")

find_package(OpenGL REQUIRED)
find_package(Glad REQUIRED MODULE)

set(ENGINE_SOURCES
	src/engine/Engine.cpp
# GRAPHICS/WRAPPERS OF OPEN GL and etc.
	src/graphics/gl/glBuffer.cpp
	src/graphics/gl/glShaderStorageBuffer.cpp
	src/graphics/gl/glUniformBuffer.cpp
	src/graphics/gl/glVertexArray.cpp
	src/graphics/gl/glShaderProgram.cpp
	src/graphics/gl/glGraphicsContext.cpp
	src/graphics/gl/glAttachment.cpp
	src/graphics/gl/glTexture.cpp
	src/graphics/gl/glFrameBuffer.cpp
	src/graphics/IGraphicsContext.cpp
# GLB IMPORTER
	src/glb/glb_image.cpp
# RENDER OBJECTS, CAMERAS AND ETC
	src/renderer/ResourceManager.cpp
	src/renderer/AssetManager.cpp
	src/renderer/Renderer.cpp
	src/renderer/RendererUploader.cpp
	src/renderer/CameraUploader.cc
	src/renderer/Viewport.cc
	src/renderer/Transform.cc
	src/renderer/LookAtCamera.cc
)

add_library(Lunar SHARED ${ENGINE_SOURCES})
target_include_directories(Lunar
	PUBLIC 
		$<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/src> 
		$<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/thirdparty/json/single_include>
	PRIVATE ${CMAKE_CURRENT_LIST_DIR}/thirdparty/stb/include
)

target_link_libraries(Lunar PRIVATE Glad OpenGL::GL)
target_compile_definitions(Lunar PRIVATE LUNAR_EXPORTS)
target_compile_features(Lunar PUBLIC cxx_std_20)
file(INSTALL ${CMAKE_CURRENT_LIST_DIR}/assets ${CMAKE_CURRENT_LIST_DIR}/shaders DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})