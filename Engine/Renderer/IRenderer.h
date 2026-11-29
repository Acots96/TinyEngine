#pragma once

namespace TinyEngine
{
    enum class GraphicsAPI
    {
        OpenGL,
        DirectX12,
        Vulkan
    };

    class IRenderer
    {
    public:
        virtual ~IRenderer() = default;

        virtual void Initialize() = 0;
        virtual void BeginFrame() = 0;
        //virtual void Draw(const RenderObject& object) = 0;
        virtual void EndFrame() = 0;
        virtual void Resize(int width, int height) = 0;
        virtual void Shutdown() = 0;
    };
}