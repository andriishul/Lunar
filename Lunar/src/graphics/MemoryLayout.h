#pragma once
#include <vector>
#include <numeric>

namespace lunar {

    enum class DATA_TYPE : uint8_t
    {
        FLOAT = 0,
        INT = 1,
        UNSIGNED_INT = 2
    };

    struct BufferElement
    {
        DATA_TYPE type;
        uint32_t count;
        uint8_t normalized;
        uint32_t offset;
    };

    struct MemoryLayout
    {
        uint32_t stride() const
        {
            return std::accumulate(elements.cbegin(), elements.cend(), 0, [](const uint32_t df, const BufferElement& e2) -> int
                {
                    auto size_of = [](const BufferElement& e) -> uint32_t { return e.count * (e.type == DATA_TYPE::FLOAT ? sizeof(float) : sizeof(unsigned)); };
                    return df + size_of(e2);
                });
        }
        std::vector<BufferElement> elements;
    };
}