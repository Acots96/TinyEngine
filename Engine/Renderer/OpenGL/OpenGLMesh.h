#pragma once

#include "Renderer/IDrawable.h"

#include <vector>
#include <filesystem>

namespace TinyEngine
{
    class OpenGLMesh : public IDrawable
    {
    private:
		std::vector<float> m_Vertices;
		std::vector<unsigned int> m_Indices;

    public:
        OpenGLMesh(std::vector<float> vertices,
            std::vector<unsigned int> indices);

        ~OpenGLMesh();

        OpenGLMesh(const OpenGLMesh&) = delete;
        OpenGLMesh& operator=(const OpenGLMesh&) = delete;

        OpenGLMesh(OpenGLMesh&& other) noexcept;
        OpenGLMesh& operator=(OpenGLMesh&& other) noexcept;

		void Draw() const override;

    private:
		void SetupMesh();
		void Release();

        static bool LoadMesh(const std::filesystem::path& meshPath, OpenGLMesh& outMesh);
    };
}