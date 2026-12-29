#include "RendererAPI.h"
#include "Buffers/IndexBuffer.h"
#include "Buffers/VertexBuffer.h"
#include "SDL3/SDL_log.h"
#include "SDL3/SDL_render.h"

namespace xse {
    bool RendererAPI::Initialize(SDL_Window* window, const RendererConfig& config) {
        if (!window) return false;

        m_Window = window;
        m_Renderer = SDL_CreateRenderer(m_Window, nullptr);

        if (!m_Renderer) {
            SDL_Log("SDL_CreateRenderer: %s", SDL_GetError());
            return false;
        }

        if (!SDL_SetRenderDrawBlendMode(
            m_Renderer,
            SDL_BLENDMODE_BLEND
        )) {
            SDL_Log("SDL_SetRenderDrawBlendMode: %s", SDL_GetError());
        }

        SetClearColor(config.clearColor);

        SetLogicalPresentation(
            config.useLogicalPresentation,
            config.logicalSize,
            config.presentationMode
        );

        SetVSync(config.vsync);

        return true;
    }

    void RendererAPI::Terminate() {
        if (!m_Renderer) return;

        SDL_DestroyRenderer(m_Renderer);

        m_Renderer = nullptr;
        m_Window = nullptr;
    }

    void RendererAPI::SetViewport(int x, int y, int width, int height) {
        if (!m_Renderer) return;
        SDL_Rect viewport = {x, y, width, height};

        SDL_SetRenderViewport(m_Renderer, &viewport);
    }

    void RendererAPI::SetClearColor(const Color& color) {
        if (!m_Renderer) return;

        SDL_SetRenderDrawColor(
            m_Renderer,
            color.r,
            color.g,
            color.b,
            color.a
        );
    }

    void RendererAPI::SetLogicalPresentation(
        bool enabled,
        const Vector2i& size,
        SDL_RendererLogicalPresentation mode
    ) {
        if (!m_Renderer) return;

        if (enabled) {
            SDL_SetRenderLogicalPresentation(
                m_Renderer,
                size.x,
                size.y,
                mode
            );
        } else {
            SDL_SetRenderLogicalPresentation(
                m_Renderer,
                0,
                0,
                SDL_LOGICAL_PRESENTATION_DISABLED
            );
        }
    }

    void RendererAPI::SetVSync(bool enabled) {
        if (!m_Renderer) return;

        if (!SDL_SetRenderVSync(m_Renderer, enabled ? 1 : 0)) {
            SDL_Log("SDL_SetRenderVSync: %s", SDL_GetError());
        }
    }

    Vector2 RendererAPI::WindowToRender(Vector2 position) const {
        if (!m_Renderer) return {};

        float x, y;
        SDL_RenderCoordinatesFromWindow(m_Renderer,
            position.x, position.y,
            &x, &y
        );

        return {x, y};
    }

    Vector2 RendererAPI::RenderToWindow(Vector2 position) const {
        if (!m_Renderer) return {};

        float x, y;
        SDL_RenderCoordinatesToWindow(m_Renderer,
            position.x, position.y,
            &x, &y
        );

        return {x, y};
    }

    void RendererAPI::Clear() {
        if (!m_Renderer) return;

        SDL_RenderClear(m_Renderer);
    }

    void RendererAPI::Present() {
        if (!m_Renderer) return;

        SDL_RenderPresent(m_Renderer);
    }

    void RendererAPI::DrawIndexed(
        SDL_Texture* texture,
        VertexBuffer& vertices,
        IndexBuffer& indices
    ) {
        if (!m_Renderer || vertices.Empty() || indices.Empty()) return;

        std::vector<SDL_Vertex> sdlVertices;
        sdlVertices.reserve(vertices.Count());

        for (const Vertex& vertex : vertices.GetVertices()) {
            SDL_Vertex result{};

            result.position = {
                vertex.x,
                vertex.y
            };

            result.color = {
                vertex.r,
                vertex.g,
                vertex.b,
                vertex.a
            };

            result.tex_coord = {
                vertex.u,
                vertex.v
            };

            sdlVertices.push_back(result);
        }

        if (!SDL_RenderGeometry(
            m_Renderer,
            texture,
            sdlVertices.data(),
            static_cast<int>(sdlVertices.size()),
            indices.GetData(),
            static_cast<int>(indices.Count())
        )) {
            SDL_Log("SDL_RenderGeometry: %s", SDL_GetError());
        }
    }
}