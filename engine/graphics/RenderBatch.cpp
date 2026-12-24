#include "RenderBatch.h"
#include "Core/Logger.h"
#include "SDL3/SDL_pixels.h"

namespace xse {
    void RenderBatch::Flush(SDL_Renderer *renderer) {
        if (m_Vertices.empty()) return;

        bool result = SDL_RenderGeometry(
            renderer,
            nullptr,
            m_Vertices.data(),
            static_cast<int>(m_Vertices.size()),
            m_Indices.data(),
            static_cast<int>(m_Indices.size())
        );

        if (!result) {
            Logger::Log(Logger::Level::Error, SDL_GetError());
        }

        Clear();
    }

    void RenderBatch::Clear() {
        m_Vertices.clear();
        m_Indices.clear();
    }

    void RenderBatch::AddRect(Vector2 position, Vector2 size, Color color) {
        const int offset = static_cast<int>(m_Vertices.size());

        SDL_FColor vertexColor {
            color.r / 255.0f,
            color.g / 255.0f,
            color.b / 255.0f,
            color.a / 255.0f,
        };

        // Top-Left
        m_Vertices.push_back({
            {position.x, position.y},
            vertexColor,
            { 0.0f, 0.0f }
        });

        // Top-Right
        m_Vertices.push_back({
            {position.x+size.x, position.y},
            vertexColor,
            { 1.0f, 0.0f }
        });
        
        // Bottom-Right
        m_Vertices.push_back({
            {position.x+size.x, position.y+size.y},
            vertexColor,
            { 1.0f, 1.0f }
        });

        // Bottom-Left
        m_Vertices.push_back({
            {position.x, position.y+size.y},
            vertexColor,
            { 0.0f, 1.0f }
        });


        // * https://stackoverflow.com/questions/77427646;
        // * Basically, SDL_RenderGeometry renders using triangles, so:
        // First triangle
        m_Indices.push_back(offset);
        m_Indices.push_back(offset + 1);
        m_Indices.push_back(offset + 2);

        // Second triangle
        m_Indices.push_back(offset);
        m_Indices.push_back(offset + 2);
        m_Indices.push_back(offset + 3);
    }
}