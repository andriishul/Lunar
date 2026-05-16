add_library(Glad STATIC 
    ${CMAKE_CURRENT_LIST_DIR}/../src/glad.c
)

target_include_directories(Glad 
    PUBLIC 
        ${CMAKE_CURRENT_LIST_DIR}/../include
)

if(WIN32)
    target_compile_options(Glad PRIVATE /W0) 
endif()

# Ensure we have the threading/dl libs needed for GL loading
target_link_libraries(Glad PRIVATE ${CMAKE_DL_LIBS})