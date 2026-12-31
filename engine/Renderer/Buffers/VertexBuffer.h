#pragma once

#include <span>
#include <vector>

#include "../Vertex.h"

namespace xse {
    class VertexBuffer {
        private:
            std::vector<Vertex> m_Data;
        
        public:
            void Add(const Vertex& vertex) {
                m_Data.push_back(vertex);
            }

            void Add(std::span<const Vertex> vertices) {
                m_Data.insert(
                    m_Data.end(),
                    vertices.begin(),
                    vertices.end()
                );
            }

            void SetData(std::span<const Vertex> vertices) {
                m_Data.assign(vertices.begin(), vertices.end());
            }

            void Clear() {
                m_Data.clear();
            }

            void Reserve(size_t capacity) {
                m_Data.reserve(capacity);
            }

            size_t Count() const {
                return m_Data.size();
            }

            bool Empty() const {
                return m_Data.empty();
            }

            const Vertex* GetData() const {
                return m_Data.data();
            }

            std::span<const Vertex> GetVertices() const {
                return m_Data;
            }
    };   
}