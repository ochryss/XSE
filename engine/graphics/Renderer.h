#pragma once
#include "Graphics/RendererState.h"
#include "Math/Color.h"
#include "Math/Vector2.h"
#include "RenderBatch.h"
#include "SDL3/SDL_render.h"

namespace xse {
    class Window;

    class Renderer {
        public:
            static void Initialize(Window* window, const RendererConfig& config = {});
            static void Terminate();

            static void Flush();
            static void Present();

            static void Clear();
            static void SetClearColor(Color color);
            
            static void DrawRect(Vector2 position, Vector2 size, Color color);
            static void DrawLine(Vector2 from, Vector2 to, Color color);
            
            static void DrawText(
                std::string text,
                Vector2 pos,
                Color color
            );
            
            static Vector2 WindowToRender(Vector2 position);
            static Vector2 RenderToWindow(Vector2 position);

            static void SetLogicalSize(Vector2i size);
            static Vector2i GetLogicalSize() { return m_State.logicalSize; }

        private:
            static SDL_Renderer* m_Handle;

            static RendererConfig m_State;
            static RenderBatch m_Batch;
    };
}