#pragma once

#include <cstdint>
#include <concepts>
#include <array>
#include <bit>

#include <NetStream/Buffer.hpp>

namespace NetStream
{
    template <typename T>
    concept ByteSource =
    requires (const T& const_source, T& source, size_t position, uint8_t* destination, size_t length)
    {
        { const_source.getLength()              } -> std::same_as<size_t>;
        { const_source.getPosition()            } -> std::same_as<size_t>;
        { source.setPosition(position)          } -> std::same_as<T&>;
        { source.readBytes(destination, length) } -> std::same_as<size_t>;
    };

    template <ByteSource Source>
    class BinaryReader
    {
    public:
        template <typename... Args>
            requires (std::constructible_from<Source, Args...>)
        constexpr BinaryReader(Args&&... args)
            : m_Source(std::forward<Args>(args)...)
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
        constexpr size_t getLength() const
        {
            return m_Source.getLength();
        }

        [[nodiscard]]
        constexpr size_t getPosition() const
        {
            return m_Source.getPosition();
        }

        [[nodiscard]]
        constexpr size_t getRemaining() const
        {
            if (getLength() < getPosition())
            {
                return 0;
            }

            return getLength() - getPosition();
        }

        constexpr Source& setPosition(size_t position)
        {
            return m_Source.setPosition(position);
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
