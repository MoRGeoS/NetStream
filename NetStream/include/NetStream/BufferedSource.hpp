#pragma once

#include <cstdint>
#include <algorithm>

#include <NetStream/Buffer.hpp>

namespace NetStream
{
    class BufferedSource
    {
    public:
        constexpr BufferedSource() = default;
        
        constexpr BufferedSource(const ConstBuffer& buffer) : m_Buffer(buffer)
        {
        }

        BufferedSource& reset(const ConstBuffer& buffer = {})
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

        constexpr BufferedSource& setPosition(size_t position)
        {
            m_Position = position;
            return *this;
        }

        [[nodiscard]]
        constexpr size_t readBytes(uint8_t* dest, size_t length)
        {
            if (getRemaining() < length)
                return 0;

            std::copy_n(
                static_cast<const uint8_t*>(m_Buffer.data()) + m_Position,
                length,
                dest
            );
            m_Position += length;

            return length;
        }

    private:
        ConstBuffer m_Buffer;
        size_t m_Position = 0;
    };
}
