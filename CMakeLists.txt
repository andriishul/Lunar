
cmake_minimum_required (VERSION 3.10)
project(Application)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "GLFW lib only" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "GLFW lib only" FORCE)

add_subdirectory(glfw)
add_subdirectory(Lunar)

set(APPLICATION_SOURCES
	${CMAKE_CURRENT_LIST_DIR}/src/GlfwContex.cxx
	${CMAKE_CURRENT_LIST_DIR}/src/GlfwWindow.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/GlfwEvents.cpp
)

add_executable(Application
	main.cpp
	${APPLICATION_SOURCES}
)

target_include_directories(Application PRIVATE
	${CMAKE_CURRENT_LIST_DIR}/src
)

target_link_libraries(Application PRIVATE Lunar PRIVATE glfw)

include(GNUInstallDirs)
install(TARGETS Lunar Application EXPORT LunarTargets
	RUNTIME DESTINATION .
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

include(CMakePackageConfigHelpers)

install(EXPORT LunarTargets DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Lunar)

configure_package_config_file("cmake/LunarConfig.cmake.in" "${CMAKE_CURRENT_BINARY_DIR}/LunarConfig.cmake" INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Lunar)

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/LunarConfig.cmake" 
		DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Lunar
)

install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Lunar/shaders" 
        DESTINATION . 
)

install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Lunar/assets" 
        DESTINATION .)