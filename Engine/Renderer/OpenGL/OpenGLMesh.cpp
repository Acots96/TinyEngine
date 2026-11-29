#include "OpenGLMesh.h"

#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>

tinyobj::ObjReader reader;
tinyobj::ObjReaderConfig config;
config.triangulate = true;

namespace TinyEngine
{
	OpenGLMesh::OpenGLMesh(std::vector<float> vertices,
		std::vector<unsigned int> indices)
		: m_Vertices(std::move(vertices)), m_Indices(std::move(indices))
	{
		if (m_Vertices.empty() || m_Indices.empty())
		{
			throw std::invalid_argument("Mesh requires vertices and indices");
		}

		SetupMesh();
	}

	OpenGLMesh::OpenGLMesh(OpenGLMesh&& other) noexcept
		: m_Vertices(std::move(other.m_Vertices)),
		m_Indices(std::move(other.m_Indices)),
		m_VAO(std::exchange(other.m_VAO, 0)),
		m_VBO(std::exchange(other.m_VBO, 0)),
		m_EBO(std::exchange(other.m_EBO, 0))
	{
	}

	OpenGLMesh& OpenGLMesh::operator=(OpenGLMesh&& other) noexcept
	{
		if (this != &other)
		{
			Release();

			m_Vertices = std::move(other.m_Vertices);
			m_Indices = std::move(other.m_Indices);

			m_VAO = std::exchange(other.m_VAO, 0);
			m_VBO = std::exchange(other.m_VBO, 0);
			m_EBO = std::exchange(other.m_EBO, 0);
		}

		return *this;
	}

	void OpenGLMesh::Draw() const
	{
		if (m_VAO == 0 || m_Indices.empty())
			return;

		glBindVertexArray(m_VAO);
		glDrawElements(
			GL_TRIANGLES,
			static_cast<GLsizei>(m_Indices.size()),
			GL_UNSIGNED_INT,
			nullptr
		);
		glBindVertexArray(0);
	}

	OpenGLMesh::~OpenGLMesh()
	{
		Release();
	}

	void OpenGLMesh::SetupMesh()
	{
        // Crear VAO.
        glGenVertexArrays(1, &m_VAO);

        // Crear VBO.
        glGenBuffers(1, &m_VBO);

        // Crear EBO.
        glGenBuffers(1, &m_EBO);

        if (m_VAO == 0 || m_VBO == 0 || m_EBO == 0)
        {
            Release();
            throw std::runtime_error(
                "Failed to create OpenGL mesh buffers"
            );
        }

        glBindVertexArray(m_VAO);

        // Subir vértices a la GPU.
        glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

        glBufferData(
            GL_ARRAY_BUFFER,
            static_cast<GLsizeiptr>(
                m_Vertices.size() * sizeof(Vertex)
                ),
            m_Vertices.data(),
            GL_STATIC_DRAW
        );

        // Subir índices a la GPU.
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);

        glBufferData(
            GL_ELEMENT_ARRAY_BUFFER,
            static_cast<GLsizeiptr>(
                m_Indices.size() * sizeof(unsigned int)
                ),
            m_Indices.data(),
            GL_STATIC_DRAW
        );

        // Position: location 0.
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(
            0,
            3,
            GL_FLOAT,
            GL_FALSE,
            sizeof(Vertex),
            reinterpret_cast<void*>(
                offsetof(Vertex, Position)
                )
        );

        // Normal: location 1.
        glEnableVertexAttribArray(1);

        glVertexAttribPointer(
            1,
            3,
            GL_FLOAT,
            GL_FALSE,
            sizeof(Vertex),
            reinterpret_cast<void*>(
                offsetof(Vertex, Normal)
                )
        );

        // TexCoords: location 2.
        glEnableVertexAttribArray(2);

        glVertexAttribPointer(
            2,
            2,
            GL_FLOAT,
            GL_FALSE,
            sizeof(Vertex),
            reinterpret_cast<void*>(
                offsetof(Vertex, TexCoords)
                )
        );

        glBindVertexArray(0);

        // No desasociamos GL_ELEMENT_ARRAY_BUFFER aquí:
        // su asociación pertenece al VAO.
	}

    void OpenGLMesh::Release()
    {
		if (m_EBO != 0)
		{
			glDeleteBuffers(1, &m_EBO);
			m_EBO = 0;
		}
		if (m_VBO != 0)
		{
			glDeleteBuffers(1, &m_VBO);
			m_VBO = 0;
		}
		if (m_VAO != 0)
		{
			glDeleteVertexArrays(1, &m_VAO);
			m_VAO = 0;
		}
    }

	bool OpenGLMesh::LoadMesh(const std::filesystem::path& meshPath,
		OpenGLMesh& outMesh)
	{
		if (!reader.ParseFromFile(meshPath.string(), config))
		{
			//throw std::runtime_error(reader.Error());
			return false;
		}

		const auto& attributes = reader.GetAttrib();
		const auto& shapes = reader.GetShapes();
		for (const auto& shape : shapes)
		{
			//shape.mesh
			for (const auto& index : shape.mesh.indices)
			{
				int idx = index.vertex_index * 3;
				const float vx = attributes.vertices[idx + 0];
				const float vy = attributes.vertices[idx + 1];
				const float vz = attributes.vertices[idx + 2];
				outMesh.m_Vertices.push_back(vx);
				outMesh.m_Vertices.push_back(vy);
				outMesh.m_Vertices.push_back(vz);
				outMesh.m_Indices.push_back(outMesh.m_Indices.size());
			}
		}

		return true;
	}
}