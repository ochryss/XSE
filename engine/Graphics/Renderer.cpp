#include "Renderer.h"
#include "Core/Window.h"
#include "Graphics/RendererState.h"
#include "Math/Color.h"
#include "Math/Vector2.h"
#include "RenderBatch.h"
#include "SDL3/SDL_render.h"
#include <cassert>
#include <vector>

namespace xse {
    SDL_Renderer* Renderer::m_Handle = nullptr;
    RendererConfig Renderer::m_State{};
    RenderBatch Renderer::m_Batch{};
    std::vector<TextBatch> Renderer::m_Texts{};

    void Renderer::Initialize(Window* window, const RendererConfig &config) {
        assert(window);
        assert(!m_Handle);

        m_Handle = SDL_CreateRenderer(&window->GetHandle(), nullptr);
        assert(m_Handle);
        
        m_State = config;

        if (m_State.useLogicalPresentation == true) {
            SDL_SetRenderLogicalPresentation(m_Handle,
                m_State.logicalSize.x, m_State.logicalSize.y,
                m_State.presentationMode
            );
        }

        SDL_SetRenderVSync(m_Handle, m_State.vsync ? 1 : 0);
        SDL_SetRenderDrawBlendMode(m_Handle, SDL_BLENDMODE_BLEND);
    }

    void Renderer::Terminate() {
        if (!m_Handle) return;

        Flush();

        SDL_DestroyRenderer(m_Handle);
        m_Handle = nullptr;
    }

    void Renderer::Flush() {
        m_Batch.Flush(m_Handle);
        for (TextBatch txt : m_Texts) {
            SDL_SetRenderDrawColor(m_Handle,
                txt.color.r, txt.color.g, txt.color.b, txt.color.a 
            );

            SDL_SetRenderScale(m_Handle, 0.45, 0.45);
            SDL_RenderDebugText(m_Handle,
                txt.pos.x, txt.pos.y,
                txt.text.c_str()
            );
            SDL_SetRenderScale(m_Handle, 1, 1);
        }

        m_Texts.clear();
    }

    void Renderer::Present() {
        Flush();
        SDL_RenderPresent(m_Handle);
    }

    void Renderer::Clear() {
        Flush();

        Color color = m_State.clearColor;
        SDL_SetRenderDrawColor(m_Handle,
            color.r, color.g, color.b, color.a 
        );
        SDL_RenderClear(m_Handle);
    }

    void Renderer::SetClearColor(Color color) {
        m_State.clearColor = color;
    }

    
    void Renderer::DrawRect(Vector2 position, Vector2 size, Color color) {
        m_Batch.AddRect(position, size, color);
    }

    void Renderer::DrawText(std::string text, Vector2 pos, Color color) {
        m_Texts.push_back({text, pos, color});
    }

    Vector2 Renderer::WindowToRender(Vector2 position) {
        float x, y;
        SDL_RenderCoordinatesFromWindow(m_Handle,
            position.x, position.y,
            &x, &y
        );

        return {x, y};
    }

    Vector2 Renderer::RenderToWindow(Vector2 position) {
        float x, y;
        SDL_RenderCoordinatesToWindow(m_Handle,
            position.x, position.y,
            &x, &y
        );

        return {x, y};
    }

    void Renderer::SetLogicalSize(Vector2i size) {
        if (size.x <= 0 || size.y <= 0) return;

        m_State.logicalSize = size;

        if (m_State.useLogicalPresentation) {
            SDL_SetRenderLogicalPresentation(
                m_Handle,
                size.x,
                size.y,
                m_State.presentationMode
            );
        }
    }
}