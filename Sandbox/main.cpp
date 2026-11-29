#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include <filesystem>

#include "Renderer/OpenGL/OpenGLShader.h"

void framebuffer_size_callback(
    GLFWwindow* window,
    int width,
    int height)
{
    glViewport(0, 0, width, height);
}

int main()
{
    // 1. Inicializar GLFW
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    // 2. Solicitar OpenGL 4.5 Core
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    glfwWindowHint(GLFW_OPENGL_PROFILE,
        GLFW_OPENGL_CORE_PROFILE);

    // 3. Crear ventana
    GLFWwindow* window = glfwCreateWindow(
        1280,
        720,
        "TinyEngine",
        nullptr,
        nullptr
    );

    if (!window)
    {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }

    // 4. Activar contexto
    glfwMakeContextCurrent(window);

    // 5. Cargar funciones OpenGL
    if (!gladLoadGLLoader(
        reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cerr << "Failed to initialize GLAD\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // 6. Configurar viewport
    glfwSetFramebufferSizeCallback(
        window,
        framebuffer_size_callback
    );

    glViewport(0, 0, 1280, 720);

    std::cout << "OpenGL: "
        << glGetString(GL_VERSION)
        << '\n';

    float vertices[] = {
    -0.5f, -0.5f, 0.0f,
     0.5f, -0.5f, 0.0f,
     0.0f,  0.5f, 0.0f
    };

    unsigned int VAO, VBO;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(vertices),
        vertices,
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        nullptr
    );

    glEnableVertexAttribArray(0);

    // Crear y utilizar el programa de shaders
    // (shaderProgram debe ser el programa compilado
    // a partir de Triangle.vert y Triangle.frag)
    TinyEngine::OpenGLShader shader(
        std::filesystem::path(TINYENGINE_SHADER_DIR) /
        "OpenGL/Triangle.vert",

        std::filesystem::path(TINYENGINE_SHADER_DIR) /
        "OpenGL/Triangle.frag"
    );
    //glUseProgram(shader);

    // 7. Bucle principal
    while (!glfwWindowShouldClose(window))
    {
        // Limpiar pantalla
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        shader.Bind();

        // Triangle
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        // Mostrar frame
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // 8. Liberar recursos
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}