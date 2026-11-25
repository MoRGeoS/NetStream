#pragma once

#include <cstdint>
#include <algorithm>

#include <NetStream/Buffer.hpp>

namespace NetStream
{
    class BasicSource
    {
    public:
        constexpr BasicSource() = default;

        constexpr BasicSource(const ConstBuffer& buffer)
            : m_Buffer(buffer)
        {
        }

        constexpr BasicSource& reset(const ConstBuffer& buffer = ConstBuffer{})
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

        constexpr BasicSource& setPosition(size_t position)
        {
            m_Position = position;
            return *this;
        }

        [[nodiscard]]
        constexpr size_t readBytes(uint8_t* destination, size_t count)
        {
            if (getLength() - getPosition() < count)
                return 0;

            std::copy_n(
                static_cast<const uint8_t*>(m_Buffer.data()) + m_Position,
                count,
                destination
            );
            m_Position += count;

            return count;
        }

    private:
        ConstBuffer m_Buffer;
        size_t m_Position = 0;
    };
}
