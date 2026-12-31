#include "RenderBatch.h"
#include "Profiler/Profiler.h"

namespace xse {
    void RenderBatch::SetTexture(SDL_Texture *texture) {
        m_Texture = texture;
    }

    bool RenderBatch::CanFit(
        size_t vertexCount,
        size_t indexCount
    ) const {
        return
            m_VertexArray.GetVertexCount() + vertexCount <= MAX_VERTICES &&
            m_VertexArray.GetIndexCount() + indexCount <= MAX_INDICES;
    }

    void RenderBatch::AddQuad(
        const Vertex& a,
        const Vertex& b,
        const Vertex& c,
        const Vertex& d
    ) {
        const int offset = static_cast<int>(m_VertexArray.GetVertexCount());

        m_VertexArray.AddVertex(a);
        m_VertexArray.AddVertex(b);
        m_VertexArray.AddVertex(c);
        m_VertexArray.AddVertex(d);

        m_VertexArray.AddIndex(offset);
        m_VertexArray.AddIndex(offset + 1);
        m_VertexArray.AddIndex(offset + 2);

        m_VertexArray.AddIndex(offset + 2);
        m_VertexArray.AddIndex(offset + 3);
        m_VertexArray.AddIndex(offset);
    }

    void RenderBatch::AddTriangle(
        const Vertex& a,
        const Vertex& b,
        const Vertex& c
    ) {
        const int offset = static_cast<int>(m_VertexArray.GetVertexCount());

        m_VertexArray.AddVertex(a);
        m_VertexArray.AddVertex(b);
        m_VertexArray.AddVertex(c);

        m_VertexArray.AddIndex(offset);
        m_VertexArray.AddIndex(offset + 1);
        m_VertexArray.AddIndex(offset + 2);
    }

    void RenderBatch::Flush(RendererAPI& renderer) {
        if (m_VertexArray.Empty()) return;

        renderer.DrawIndexed(
            m_Texture,
            m_VertexArray
        );
        Profiler::RecordBatchFlush();

        Clear();
    }

    void RenderBatch::Clear() {
        m_VertexArray.Clear();
        m_Texture = nullptr;
    }
}