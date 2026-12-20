#pragma once

#include <cstdint>
#include <concepts>
#include <array>
#include <bit>

#include <NetStream/Buffer.hpp>

namespace NetStream
{
    template <typename T>
    concept Source =
    requires (T& source, uint8_t* destination, size_t length)
    {
        { source.readBytes(destination, length) } -> std::same_as<size_t>;
    };

    template <Source Source>
    class Reader
    {
    public:
        template <typename... Args>
        requires (std::constructible_from<Source, Args...>)
        constexpr Reader(Args&&... args) : m_Source(std::forward<Args>(args)...)
        {
        }

        [[nodiscard]]
        constexpr Source& getSource()
        {
            return m_Source;
        }

        [[nodiscard]]
        constexpr const Source& getSource() const
        {
            return m_Source;
        }

        [[nodiscard]]
        constexpr size_t readBytes(uint8_t* destination, size_t count)
        {
            return m_Source.readBytes(destination, count);
        }

        template <typename T>
        requires (std::is_trivially_copyable_v<T>)
        [[nodiscard]]
        constexpr bool readRaw(T& object)
        {
            using buffer = std::array<uint8_t, sizeof(T)>;

            if (std::is_constant_evaluated())
            {
                buffer destination;
                if (this->readBytes(destination.data(), destination.size()) != destination.size())
                    return false;
                
                object = std::bit_cast<T>(destination);
                return true;
            }
            else
            {
                return this->readBytes(std::addressof(object), sizeof(T)) == sizeof(T);
            }
        }

        [[nodiscard]]
        constexpr bool read(const MutableBuffer& buffer, size_t count)
        {
            if (buffer.size() < count)
                return false;

            return this->readBytes(buffer.data(), count) == count;
        }
        
    private:
        Source m_Source;
    };
}
