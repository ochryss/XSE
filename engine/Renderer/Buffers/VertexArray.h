#pragma once

#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include <cstddef>
#include <span>

namespace xse {
    class VertexArray {
        private:
            VertexBuffer m_VertexBuffer;
            IndexBuffer m_IndexBuffer;

        public:
            VertexBuffer& GetVertexBuffer() { return m_VertexBuffer; }
            IndexBuffer& GetIndexBuffer() { return m_IndexBuffer; }

            const VertexBuffer& GetVertexBuffer() const { return m_VertexBuffer; }
            const IndexBuffer& GetIndexBuffer() const { return m_IndexBuffer; }

            size_t GetVertexCount() const { return m_VertexBuffer.Count(); }
            size_t GetIndexCount() const { return m_IndexBuffer.Count(); }

            std::span<const Vertex> GetVertices() const { return m_VertexBuffer.GetVertices(); }
            std::span<const int> GetIndices() const { return m_IndexBuffer.GetIndices(); }

            void AddVertex(const Vertex& vertex) { m_VertexBuffer.Add(vertex); }
            void AddIndex(int index) { m_IndexBuffer.Add(index); }

            void AddVertices(std::span<const Vertex> vertices) { m_VertexBuffer.Add(vertices); }
            void AddIndices(std::span<const int> indices) { m_IndexBuffer.Add(indices); }

            void Clear() {
                m_VertexBuffer.Clear();
                m_IndexBuffer.Clear();
            }

            bool Empty() const { return m_IndexBuffer.Empty() || m_VertexBuffer.Empty(); }
    };
}