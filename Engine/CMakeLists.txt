# CMakeList.txt : Top-level CMake project file, do global configuration
# and include sub-projects here.
#
add_library(TinyEngine STATIC
    Core/Engine.cpp
 "Renderer/OpenGL/OpenGLShader.h" "Renderer/OpenGL/OpenGLShader.cpp" "Renderer/IRenderer.h" "Renderer/OpenGL/OpenGLRenderer.h" "Renderer/OpenGL/OpenGLRenderer.cpp" "Renderer/OpenGL/OpenGLMesh.h" "Renderer/OpenGL/OpenGLMesh.cpp")

target_compile_features(TinyEngine PUBLIC cxx_std_20)

target_include_directories(TinyEngine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(TinyEngine
    PUBLIC
        GLFW_INCLUDE_NONE
)

target_link_libraries(TinyEngine
    PUBLIC
        glfw
        glad::glad
        glm::glm
        opengl32
)