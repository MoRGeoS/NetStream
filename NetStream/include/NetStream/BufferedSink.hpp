#pragma once

#include <cstdint>
#include <algorithm>

#include <NetStream/Buffer.hpp>

namespace NetStream
{
    class BufferedSink
    {
    public:
        constexpr BufferedSink() = default;
        
        constexpr BufferedSink(const MutableBuffer& buffer) : m_Buffer(buffer)
        {
        }

        BufferedSink& reset(const MutableBuffer& buffer = {})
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

        [[nodiscard]]
        constexpr size_t getRemaining() const
        {
            return getLength() - getPosition();
        }

        constexpr BufferedSink& setPosition(size_t position)
        {
            m_Position = position;
            return *this;
        }

        [[nodiscard]]
        constexpr size_t writeBytes(const uint8_t* source, size_t length)
        {
            if (getRemaining() < length)
                return 0;

            std::copy_n(
                source,
                length,
                static_cast<uint8_t*>(m_Buffer.data()) + m_Position
            );
            m_Position += length;

            return length;
        }

    private:
        MutableBuffer m_Buffer;
        size_t m_Position = 0;
    };
}
