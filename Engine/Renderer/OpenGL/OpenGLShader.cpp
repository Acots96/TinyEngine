#pragma once

#include "OpenGLShader.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>
#include <utility>

namespace TinyEngine
{
    // --------------------------------------------------------
    // Constructor
    // --------------------------------------------------------

    OpenGLShader::OpenGLShader(
        const std::filesystem::path& vertexPath,
        const std::filesystem::path& fragmentPath)
    {
        // Leer archivos GLSL.
        const std::string vertexSource = ReadFile(vertexPath);
        const std::string fragmentSource = ReadFile(fragmentPath);

        // Compilar vertex shader.
        const GLuint vertexShader = CompileShader(
            GL_VERTEX_SHADER,
            vertexSource
        );

        GLuint fragmentShader = 0;

        try
        {
            // Compilar fragment shader.
            fragmentShader = CompileShader(
                GL_FRAGMENT_SHADER,
                fragmentSource
            );
        }
        catch (...)
        {
            glDeleteShader(vertexShader);
            throw;
        }

        // Crear programa OpenGL.
        m_RendererID = glCreateProgram();

        if (m_RendererID == 0)
        {
            glDeleteShader(vertexShader);
            glDeleteShader(fragmentShader);

            throw std::runtime_error(
                "Failed to create OpenGL shader program"
            );
        }

        // Adjuntar shaders.
        glAttachShader(m_RendererID, vertexShader);
        glAttachShader(m_RendererID, fragmentShader);

        // Enlazar programa.
        glLinkProgram(m_RendererID);

        GLint success = GL_FALSE;

        glGetProgramiv(
            m_RendererID,
            GL_LINK_STATUS,
            &success
        );

        // Eliminar shaders individuales.
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        if (success != GL_TRUE)
        {
            GLint logLength = 0;

            glGetProgramiv(
                m_RendererID,
                GL_INFO_LOG_LENGTH,
                &logLength
            );

            std::vector<char> infoLog(
                static_cast<std::size_t>(logLength > 0 ? logLength : 1)
            );

            glGetProgramInfoLog(
                m_RendererID,
                logLength,
                nullptr,
                infoLog.data()
            );

            glDeleteProgram(m_RendererID);
            m_RendererID = 0;

            throw std::runtime_error(
                "Shader program linking failed:\n" +
                std::string(infoLog.data())
            );
        }
    }

    // --------------------------------------------------------
    // Destructor
    // --------------------------------------------------------

    OpenGLShader::~OpenGLShader()
    {
        if (m_RendererID != 0)
        {
            glDeleteProgram(m_RendererID);
        }
    }

    // --------------------------------------------------------
    // Move constructor
    // --------------------------------------------------------

    OpenGLShader::OpenGLShader(OpenGLShader&& other) noexcept
        : m_RendererID(std::exchange(other.m_RendererID, 0))
    {
    }

    // --------------------------------------------------------
    // Move assignment
    // --------------------------------------------------------

    OpenGLShader& OpenGLShader::operator=(OpenGLShader&& other) noexcept
    {
        if (this != &other)
        {
            if (m_RendererID != 0)
            {
                glDeleteProgram(m_RendererID);
            }

            m_RendererID = std::exchange(
                other.m_RendererID,
                0
            );
        }

        return *this;
    }

    // --------------------------------------------------------
    // Bind / Unbind
    // --------------------------------------------------------

    void OpenGLShader::Bind() const
    {
        glUseProgram(m_RendererID);
    }

    void OpenGLShader::Unbind() const
    {
        glUseProgram(0);
    }

    // --------------------------------------------------------
    // GetRendererID
    // --------------------------------------------------------

    GLuint OpenGLShader::GetRendererID() const
    {
        return m_RendererID;
    }

    // --------------------------------------------------------
    // Read GLSL file
    // --------------------------------------------------------

    std::string OpenGLShader::ReadFile(const std::filesystem::path& path)
    {
        std::ifstream file(path, std::ios::binary);

        if (!file.is_open())
        {
            throw std::runtime_error(
                "Failed to open shader file: " +
                path.string()
            );
        }

        std::stringstream buffer;
        buffer << file.rdbuf();

        if (file.bad())
        {
            throw std::runtime_error(
                "Failed to read shader file: " +
                path.string()
            );
        }

        return buffer.str();
    }

    // --------------------------------------------------------
    // Compile shader
    // --------------------------------------------------------

    GLuint OpenGLShader::CompileShader(GLenum type,
        const std::string& source)
    {
        const GLuint shader = glCreateShader(type);

        if (shader == 0)
        {
            throw std::runtime_error(
                "Failed to create OpenGL shader object"
            );
        }

        const char* sourcePointer = source.c_str();

        glShaderSource(
            shader,
            1,
            &sourcePointer,
            nullptr
        );

        glCompileShader(shader);

        GLint success = GL_FALSE;

        glGetShaderiv(
            shader,
            GL_COMPILE_STATUS,
            &success
        );

        if (success != GL_TRUE)
        {
            GLint logLength = 0;

            glGetShaderiv(
                shader,
                GL_INFO_LOG_LENGTH,
                &logLength
            );

            std::vector<char> infoLog(
                static_cast<std::size_t>(logLength > 0 ? logLength : 1)
            );

            glGetShaderInfoLog(
                shader,
                logLength,
                nullptr,
                infoLog.data()
            );

            glDeleteShader(shader);

            const std::string shaderType =
                type == GL_VERTEX_SHADER
                ? "Vertex Shader"
                : "Fragment Shader";

            throw std::runtime_error(
                shaderType + " compilation failed:\n" +
                std::string(infoLog.data())
            );
        }

        return shader;
    }

    // --------------------------------------------------------
    // Uniform location
    // --------------------------------------------------------

    GLint OpenGLShader::GetUniformLocation(std::string_view name) const
    {
        const std::string uniformName(name);

        const GLint location = glGetUniformLocation(
            m_RendererID,
            uniformName.c_str()
        );

        if (location == -1)
        {
            // Puede tratarse de un uniform inexistente
            // o que el compilador haya optimizado.
        }

        return location;
    }

    // --------------------------------------------------------
    // Uniform setters
    // --------------------------------------------------------

    void OpenGLShader::SetInt(std::string_view name, int value) const
    {
        glUniform1i(
            GetUniformLocation(name),
            value
        );
    }

    void OpenGLShader::SetFloat(std::string_view name, float value) const
    {
        glUniform1f(
            GetUniformLocation(name),
            value
        );
    }

    void OpenGLShader::SetFloat2(std::string_view name, 
        float x, float y) const
    {
        glUniform2f(
            GetUniformLocation(name),
            x,
            y
        );
    }

    void OpenGLShader::SetFloat3(std::string_view name, 
        float x, float y, float z) const
    {
        glUniform3f(
            GetUniformLocation(name),
            x,
            y,
            z
        );
    }

    void OpenGLShader::SetFloat4(std::string_view name, 
        float x, float y, float z, float w) const
    {
        glUniform4f(
            GetUniformLocation(name),
            x,
            y,
            z,
            w
        );
    }
}