#pragma once

#include <vector>
#include <span>

namespace xse {
    class IndexBuffer {
        private:
            std::vector<int> m_Data;

        public:
            void Add(int index) {
                m_Data.push_back(index);
            }

            void Add(std::span<const int> indices, int vertexOffset = 0) {
                for (int index : indices)
                    m_Data.push_back(index + vertexOffset);
            }

            void SetData(std::span<const int> indices) {
                m_Data.assign(indices.begin(), indices.end());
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

            const int* GetData() const {
                return m_Data.data();
            }

            std::span<const int> GetIndices() const {
                return m_Data;
            }
    };
}