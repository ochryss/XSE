#pragma once
#include "Buffers/IndexBuffer.h"
#include "Buffers/VertexBuffer.h"
#include "RendererConfig.h"
#include "Math/Color.h"
#include "Math/Vector2.h"
#include "SDL3/SDL_render.h"

namespace xse {
    class RendererAPI {
        private:
            SDL_Window* m_Window = nullptr;
            SDL_Renderer* m_Renderer = nullptr;

        public:
            ~RendererAPI() = default;

            bool Initialize(
                SDL_Window* window,
                const RendererConfig& config
            );

            void Terminate();

            void SetViewport(int x, int y, int width, int height);

            void SetClearColor(const Color& color);

            void SetLogicalPresentation(
                bool enabled,
                const Vector2i& size,
                SDL_RendererLogicalPresentation mode
            );

            void SetVSync(bool enabled);

            Vector2 WindowToRender(Vector2 position) const;
            Vector2 RenderToWindow(Vector2 position) const;

            void Clear();
            void Present();

            void DrawIndexed(
                SDL_Texture* texture,
                VertexBuffer& vertices,
                IndexBuffer& indices
            );

            SDL_Renderer* GetNativeRenderer() const {
                return m_Renderer;
            }
    };
}