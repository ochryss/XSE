#pragma once
#include "Math/Color.h"
#include "Math/Vector2.h"
#include "SDL3/SDL_render.h"
#include <vector>

namespace xse {
    class RenderBatch {
        public:
            void AddRect(Vector2 position, Vector2 size, Color color);

            void Flush(SDL_Renderer* renderer);
            void Clear();

            // * DEBUG
            int GetVertices() { return m_Vertices.size(); }
            int GetTriangles() { return m_Indices.size() / 3; }
            // *

        private:
            std::vector<SDL_Vertex> m_Vertices;
            std::vector<int> m_Indices;
    };
}