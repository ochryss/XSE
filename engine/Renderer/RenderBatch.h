#pragma once
#include "Buffers/VertexArray.h"
#include "RendererAPI.h"
#include "Vertex.h"

struct SDL_Texture;

namespace xse {
    class RenderBatch {
        private:
            static constexpr size_t MAX_VERTICES = 65532;
            static constexpr size_t MAX_INDICES = 98304;

            VertexArray m_VertexArray;
            SDL_Texture* m_Texture = nullptr;
        
        public:
            bool CanFit(size_t vertexCount, size_t indexCount) const;

            void SetTexture(SDL_Texture* texture);

            void AddQuad(
                const Vertex& a,
                const Vertex& b,
                const Vertex& c,
                const Vertex& d
            );

            void AddTriangle(
                const Vertex& a,
                const Vertex& b,
                const Vertex& c
            );

            void AddMesh(
                const std::vector<Vertex>& vertices,
                const std::vector<int>& indices
            );

            void Flush(RendererAPI& renderer);
            void Clear();

            // * DEBUG PURPOSES
            int VerticesCount() const { return m_VertexArray.GetVertexCount(); }
            int IndicesCount() const { return m_VertexArray.GetIndexCount(); }
            // *

            SDL_Texture* GetTexture() const {
                return m_Texture;
            }
    };
}