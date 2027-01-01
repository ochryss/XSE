#include "Renderer.h"
#include "Math/Color.h"
#include "Math/Vector2.h"
#include "Profiler/Profiler.h"
#include "RenderBatch.h"
#include "RendererAPI.h"
#include "SDL3/SDL_render.h"
#include "Vertex.h"

namespace xse {
    namespace { // Private
        constexpr float PI = 3.141592f;
    }

    // ! Hacky, Must be replaced
    void Renderer::DrawText(std::string text, Vector2 pos, Color color) {
        m_Texts.push_back({text, pos, color});
    }

    bool Renderer::Initialize(
        SDL_Window *window,
        const RendererConfig &config
    ) {
        if (s_API) return true;

        s_API = new RendererAPI();

        if (!s_API) return false;

        if (!s_API->Initialize(window, config)) {
            delete s_API;
            s_API = nullptr;
            return false;
        }

        s_State = {
            .useLogicalPresentation = config.useLogicalPresentation,
            .logicalSize = config.logicalSize,
            .presentationMode = config.presentationMode,
            .vsync = config.vsync,
            .clearColor = config.clearColor
        };

        if (!s_State.useLogicalPresentation) {
            s_State.logicalSize = s_API->WindowSize();
        }

        ClearBatches();

        return true;
    }

    void Renderer::Terminate() {
        if (!s_API) return;

        Flush();
        
        s_API->Terminate();

        delete s_API;
        s_API = nullptr;
    }

    void Renderer::BeginFrame() {
        if (!s_API) return;

        s_API->Clear();
    }

    void Renderer::EndFrame() {
        if (!s_API) return;

        Flush();
        s_API->Present();
    }

    void Renderer::Flush() {
        Profiler::OnDrawCall(VerticesCount(), IndicesCount());

        for (size_t i = 0; i < s_ActiveBatchCount; i++) {
            s_Batches[i].Flush(*s_API);
        }

        ClearBatches();
        // ! REPLACE ASAP
        SDL_Renderer* native = s_API->GetNativeRenderer();
        for (TextBatch txt : m_Texts) {
            SDL_SetRenderDrawColor(native,
                txt.color.r, txt.color.g, txt.color.b, txt.color.a 
            );

            SDL_SetRenderScale(native, 0.45, 0.45);
            SDL_RenderDebugText(native,
                txt.pos.x, txt.pos.y,
                txt.text.c_str()
            );
            SDL_SetRenderScale(native, 1, 1);
        }

        SDL_SetRenderDrawColor(native,
            s_State.clearColor.r, s_State.clearColor.g, s_State.clearColor.b, s_State.clearColor.a
        );
        m_Texts.clear();
    }

    void Renderer::ClearBatches() {
        for (size_t i = 0; i < s_ActiveBatchCount; i++) {
            s_Batches[i].Clear();
        }

        s_ActiveBatchCount = 0;
    }

    RenderBatch& Renderer::GetBatch(
        SDL_Texture* texture,
        size_t vertexCount,
        size_t indexCount
    ) {
        if (s_ActiveBatchCount > 0) {
            RenderBatch& batch = s_Batches[s_ActiveBatchCount - 1];

            if (batch.GetTexture() == texture && batch.CanFit(vertexCount, indexCount)) {
                return batch;
            }
        }

        if (s_ActiveBatchCount >= s_Batches.size()) {
            s_Batches.emplace_back();
        }

        RenderBatch& batch = s_Batches[s_ActiveBatchCount++];

        batch.Clear();
        batch.SetTexture(texture);
        Profiler::m_RenderBatches = s_ActiveBatchCount;

        return batch;
    }

    Vertex Renderer::MakeVertex(
        float x, float y,
        const Color &color,
        float u, float v
    ) {
        const Color normalizedColor = color.Normalized();
        return {
            x, y,
            normalizedColor.r,
            normalizedColor.g,
            normalizedColor.b,
            normalizedColor.a,
            u,
            v
        };
    }

    void Renderer::SubmitQuad(
        SDL_Texture *texture,
        const Vertex &a,
        const Vertex &b,
        const Vertex &c,
        const Vertex &d
    ) {
        if (!s_API) return;
        RenderBatch& batch = GetBatch(texture, 4, 6);

        if (batch.GetTexture() != texture) {
            Flush();
            batch.SetTexture(texture);
        }

        batch.AddQuad(a, b, c, d);
    }

    void Renderer::SetClearColor(const Color& color) {
        s_State.clearColor = color;

        if (s_API) {
            s_API->SetClearColor(color);
        }
    }

    void Renderer::SetVSync(bool enabled) {
        s_State.vsync = enabled;

        if (s_API) {
            s_API->SetVSync(enabled);
        }
    }

    Vector2 Renderer::WindowToRender(Vector2 position) {
        if (!s_API) return {};
        return s_API->WindowToRender(position);
    };

    Vector2 Renderer::RenderToWindow(Vector2 position) {
        if (!s_API) return {};
        return s_API->RenderToWindow(position);
    };

    void Renderer::SetLogicalPresentation(
        bool enabled,
        const Vector2i& size,
        SDL_RendererLogicalPresentation mode
    ) {
        s_State.useLogicalPresentation = enabled;
        s_State.logicalSize = size;
        s_State.presentationMode = mode;

        if (s_API) {
            Flush();

            s_API->SetLogicalPresentation(
                enabled,
                size,
                mode
            );
        }
    }

    void Renderer::SetViewport(
        int x,
        int y,
        int width,
        int height
    ) {
        if (!s_API) return;

        Flush();

        s_API->SetViewport(x, y, width, height);
    }

    void Renderer::DrawRectangle(
        const Vector2& position,
        const Vector2& size,
        const Color& color
    ) {
        SubmitQuad(
            nullptr,
            MakeVertex(position.x, position.y, color),
            MakeVertex(position.x + size.x, position.y, color),
            MakeVertex(position.x + size.x, position.y + size.y, color),
            MakeVertex(position.x, position.y + size.y, color)
        );
    }

    void Renderer::DrawRectangleOutline(
        const Vector2& position,
        const Vector2& size,
        const Color& color,
        float thickness
    ) {
        if (thickness <= 0.0f) return;

        const Vector2 topLeft = position;
        const Vector2 topRight = {
            position.x + size.x,
            position.y
        };

        const Vector2 bottomRight = {
            position.x + size.x,
            position.y + size.y
        };

        const Vector2 bottomLeft = {
            position.x,
            position.y + size.y
        };

        DrawLine(topLeft, topRight, color, thickness);
        DrawLine(topRight, bottomRight, color, thickness);
        DrawLine(bottomRight, bottomLeft, color, thickness);
        DrawLine(bottomLeft, topLeft, color, thickness);
    }

    void Renderer::DrawLine(
        const Vector2& start,
        const Vector2& end,
        const Color& color,
        float thickness
    ) {
        const Vector2 distance = end - start;
        const float length = distance.Length();

        if (length <= 0.0001f || thickness <= 0.0f) return;

        const float half = thickness * 0.5f;

        const float nx = -distance.y / length * half;
        const float ny =  distance.x / length * half;

        SubmitQuad(
            nullptr,
            MakeVertex(start.x + nx, start.y + ny, color),
            MakeVertex(end.x + nx, end.y + ny, color),
            MakeVertex(end.x - nx, end.y - ny, color),
            MakeVertex(start.x - nx, start.y - ny, color)
        );
    }

    // * Demonstration of how it works:
    // * https://www.desmos.com/calculator/ztgti2byzq
    void Renderer::DrawCircle(
        const Vector2& position,
        float radius,
        const Color& color,
        int segments
    ) {
        if (!s_API || radius <= 0.0f || segments < 3) return;
        RenderBatch& batch = GetBatch(nullptr, segments*3, segments*3);

        for (int i = 0; i < segments; ++i) {
            const float angle0 = (2.0f * PI * i) / segments;
            const float angle1 = (2.0f * PI * (i + 1)) / segments;

            const Vertex center = MakeVertex(
                position.x,
                position.y,
                color
            );

            const Vertex a = MakeVertex(
                position.x + std::cos(angle0) * radius,
                position.y + std::sin(angle0) * radius,
                color
            );

            const Vertex b = MakeVertex(
                position.x + std::cos(angle1) * radius,
                position.y + std::sin(angle1) * radius,
                color
            );

            batch.AddTriangle(center, a, b);
        }
    }

    void Renderer::DrawTexture(
        SDL_Texture* texture,
        const Vector2& position,
        const Vector2& size,
        const Color& tint
    ) {
        if (!texture) return;

        float textureWidth = 0.0f;
        float textureHeight = 0.0f;

        if (!SDL_GetTextureSize(
            texture,
            &textureWidth,
            &textureHeight
        )) {
            return;
        }

        SubmitQuad(
            texture,
            MakeVertex(position.x, position.y, tint, 0.0f, 0.0f),
            MakeVertex(position.x + size.x, position.y, tint, 1.0f, 0.0f),
            MakeVertex(position.x + size.x, position.y + size.y, tint, 1.0f, 1.0f),
            MakeVertex(position.x, position.y + size.y, tint, 0.0f, 1.0f)
        );
    }
}