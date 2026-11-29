#pragma once

#pragma once

#include <filesystem>
#include <string>
#include <string_view>

#include <glad/glad.h>

namespace TinyEngine
{
    class OpenGLShader
    {
    public:
        OpenGLShader(
            const std::filesystem::path& vertexPath,
            const std::filesystem::path& fragmentPath
        );

        ~OpenGLShader();

        // Un Shader es propietario de un recurso OpenGL.
        // Evitamos copias accidentales.
        OpenGLShader(const OpenGLShader&) = delete;
        OpenGLShader& operator=(const OpenGLShader&) = delete;

        // Permitimos transferir la propiedad.
        OpenGLShader(OpenGLShader&& other) noexcept;
        OpenGLShader& operator=(OpenGLShader&& other) noexcept;

        // Activar y desactivar el programa.
        void Bind() const;
        void Unbind() const;

        // Obtener el identificador OpenGL.
        GLuint GetRendererID() const;

        // Uniforms.
        void SetInt(std::string_view name, int value) const;
        void SetFloat(std::string_view name, float value) const;
        void SetFloat2(
            std::string_view name,
            float x,
            float y
        ) const;

        void SetFloat3(
            std::string_view name,
            float x,
            float y,
            float z
        ) const;

        void SetFloat4(
            std::string_view name,
            float x,
            float y,
            float z,
            float w
        ) const;

    private:
        static std::string ReadFile(
            const std::filesystem::path& path
        );

        static GLuint CompileShader(
            GLenum type,
            const std::string& source
        );

        GLint GetUniformLocation(
            std::string_view name
        ) const;

    private:
        GLuint m_RendererID = 0;
    };
}