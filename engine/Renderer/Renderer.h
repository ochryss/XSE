#pragma once

#include <SDL3/SDL.h>

#include "RendererAPI.h"
#include "RendererConfig.h"
#include "RenderBatch.h"

#include "Math/Vector2.h"
#include "Math/Color.h"
#include "SDL3/SDL_video.h"
#include "Vertex.h"

namespace xse {
    struct TextBatch {
        std::string text;
        Vector2 pos;
        Color color;
    };

    class Renderer {
        private:
            inline static RendererAPI* s_API = nullptr;
            inline static RenderBatch s_Batch;
            inline static RendererState s_State;
            inline static std::vector<TextBatch> m_Texts;
        
        private:
            static void Flush();

            static Vertex MakeVertex(
                float x, float y,
                const Color& color,
                float u = 0.0f,
                float v = 0.0f
            );

            static void SubmitQuad(
                SDL_Texture* texture,
                const Vertex& a,
                const Vertex& b,
                const Vertex& c,
                const Vertex& d
            );
        
        public:
            static bool Initialize(
                SDL_Window* window,
                const RendererConfig& config = {}
            );

            static void Terminate();

            static void BeginFrame();
            static void EndFrame();

            static void SetClearColor(const Color& color);
            static void SetVSync(bool enabled);

            static Vector2 WindowToRender(Vector2 position);
            static Vector2 RenderToWindow(Vector2 position);

            void SetLogicalPresentation(
                bool enabled,
                const Vector2i& size,
                SDL_RendererLogicalPresentation mode =
                    SDL_LOGICAL_PRESENTATION_LETTERBOX
            );

            // ! Hacky, Must be replaced
            static void DrawText(
                std::string text,
                Vector2 pos,
                Color color
            );

            static void SetViewport(
                int x,
                int y,
                int width,
                int height
            );

            static void DrawRectangle(
                const Vector2& position,
                const Vector2& size,
                const Color& color
            );

            static void DrawRectangleOutline(
                const Vector2& position,
                const Vector2& size,
                const Color& color,
                float thickness = 1.0f
            );

            static void DrawLine(
                const Vector2& start,
                const Vector2& end,
                const Color& color,
                float thickness = 1.0f
            );

            static void DrawCircle(
                const Vector2& position,
                float radius,
                const Color& color,
                int segments = 32
            );

            static void DrawTexture(
                SDL_Texture* texture,
                const Vector2& position,
                const Vector2& size,
                const Color& tint = { 255, 255, 255, 255 }
            );

            // * DEBUG PURPOSES
            static int VerticesCount() { return s_Batch.VerticesCount(); }
            static int IndicesCount() { return s_Batch.IndicesCount(); }
            // *

            static const RendererState& GetState() {
                return s_State;
            }

            static RendererAPI* GetAPI() {
                return s_API;
            }
    };
}