#pragma once

#include <cstddef>

namespace NetStream
{
    class MutableBuffer
    {
    public:
        constexpr MutableBuffer() = default;

        constexpr MutableBuffer(void* data, size_t length)
            : m_Data(data)
            , m_Length(length)
        {
        }

        template <typename T>
        constexpr MutableBuffer(T* first, size_t count)
            : m_Data(first)
            , m_Length(sizeof(T) * count)
        {
        }

        template <typename T, size_t Extent>
        constexpr MutableBuffer(T (&data)[Extent])
            : m_Data(data)
            , m_Length(sizeof(T) * Extent)
        {
        }

        [[nodiscard]]
        constexpr void* data() const
        {
            return m_Data;
        }

        [[nodiscard]]
        constexpr size_t size() const
        {
            return m_Length;
        }

    private:
        void* m_Data = nullptr;
        size_t m_Length = 0;
    };

    class ConstBuffer
    {
    public:
        constexpr ConstBuffer() = default;

        constexpr ConstBuffer(const MutableBuffer& buffer)
            : m_Data(buffer.data())
            , m_Length(buffer.size())
        {
        }

        constexpr ConstBuffer(const void* data, size_t length)
            : m_Data(data)
            , m_Length(length)
        {
        }

        template <typename T>
        constexpr ConstBuffer(const T* first, size_t count)
            : m_Data(first)
            , m_Length(sizeof(T) * count)
        {
        }

        template <typename T, size_t Extent>
        constexpr ConstBuffer(const T (&data)[Extent])
            : m_Data(data)
            , m_Length(sizeof(T) * Extent)
        {
        }

        [[nodiscard]]
        constexpr const void* data() const
        {
            return m_Data;
        }

        [[nodiscard]]
        constexpr size_t size() const
        {
            return m_Length;
        }

    private:
        const void* m_Data = nullptr;
        size_t m_Length = 0;
    };
}
