#include "MeshLoader.h"

#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>

tinyobj::ObjReader reader;
tinyobj::ObjReaderConfig config;
config.triangulate = true;

namespace TinyEngine
{
    MeshLoader::MeshLoader(const std::filesystem::path& meshPath)
	{
		if (!reader.ParseFromFile(meshPath.string(), config))
		{
			throw std::runtime_error(reader.Error());
		}

		const auto& attributes = reader.GetAttrib();
		const auto& shapes = reader.GetShapes();

		for (const auto& shape : shapes)
		{
			for (const auto& index : shape.mesh.indices)
			{
				const float vx = attributes.vertices[3 * index.vertex_index + 0];
				const float vy = attributes.vertices[3 * index.vertex_index + 1];
				const float vz = attributes.vertices[3 * index.vertex_index + 2];
				// Aquí puedes almacenar los vértices en tu estructura de datos de malla.
			}
		}
	}
}