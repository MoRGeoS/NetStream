#pragma once

#include <cstdint>
#include <algorithm>

#include <NetStream/Buffer.hpp>

namespace NetStream
{
    class BasicSink
    {
    public:
        constexpr BasicSink() = default;

        constexpr BasicSink(const MutableBuffer& buffer)
            : m_Buffer(buffer)
        {
        }

        constexpr BasicSink& reset(const MutableBuffer& buffer = MutableBuffer{})
        {
            m_Buffer = buffer;
            m_Position = 0;

            return *this;
        }

        [[nodiscard]]
        constexpr size_t getLength() const
        {
            return m_Buffer.size();
        }

        [[nodiscard]]
        constexpr size_t getPosition() const
        {
            return m_Position;
        }

        constexpr BasicSink& setPosition(size_t position)
        {
            m_Position = position;
            return *this;
        }

        [[nodiscard]]
        constexpr size_t writeBytes(const uint8_t* source, size_t count)
        {
            if (getLength() - getPosition() < count)
                return 0;

            std::copy_n(
                source,
                count,
                static_cast<uint8_t*>(m_Buffer.data()) + m_Position
            );
            m_Position += count;

            return count;
        }

    private:
        MutableBuffer m_Buffer;
        size_t m_Position = 0;
    };
}
