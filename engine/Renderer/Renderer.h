#pragma once

#include <SDL3/SDL.h>
#include <numeric>
#include <vector>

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

            inline static std::vector<RenderBatch> s_Batches;
            inline static size_t s_ActiveBatchCount = 0;

            inline static RendererState s_State;
            inline static std::vector<TextBatch> m_Texts;
        
        private:
            static RenderBatch& GetBatch(
                SDL_Texture* texture,
                size_t vertexCount,
                size_t indexCount
            );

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

            static void Flush();
            static void ClearBatches();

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
            static int VerticesCount() {
                int sum = 0;
                for (auto& i : s_Batches) sum += i.VerticesCount();
                return sum;
            }

            static int IndicesCount() {
                int sum = 0;
                for (auto& i : s_Batches) sum += i.IndicesCount();
                return sum;
            }
            // *

            static const RendererState& GetState() {
                return s_State;
            }

            static RendererAPI* GetAPI() {
                return s_API;
            }
    };
}