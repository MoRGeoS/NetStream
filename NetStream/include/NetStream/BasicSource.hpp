#pragma once

#include <cstdint>
#include <cstring>
#include <algorithm>

namespace NetStream
{
    class BasicSource
    {
    public:
        constexpr BasicSource() = default;

        constexpr BasicSource(const uint8_t* buffer, size_t length)
            : m_Buffer(buffer)
            , m_Length(length)
        {
        }

        template <size_t N>
        constexpr BasicSource(const uint8_t (&buffer)[N])
            : m_Buffer(buffer)
            , m_Length(N)
        {
        }

        constexpr BasicSource& reset(const uint8_t* buffer = nullptr, size_t length = 0)
        {
            m_Buffer = buffer;
            m_Length = length;
            m_Position = 0;

            return *this;
        }

        [[nodiscard]]
        constexpr size_t getLength() const
        {
            return m_Length;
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

            std::copy_n(m_Buffer + m_Position, count, destination);
            m_Position += count;

            return count;
        }

    private:
        const uint8_t* m_Buffer = nullptr;
        size_t m_Length = 0;
        size_t m_Position = 0;
    };
}
