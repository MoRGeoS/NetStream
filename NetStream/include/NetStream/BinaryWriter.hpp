#pragma once

#include <cstdint>
#include <concepts>
#include <array>
#include <bit>

#include <NetStream/Buffer.hpp>

namespace NetStream
{
    template <typename T>
    concept ByteSink =
    requires (const T& const_sink, T& sink, size_t position, const uint8_t* source, size_t length)
    {
        { const_sink.getLength()          } -> std::same_as<size_t>;
        { const_sink.getPosition()        } -> std::same_as<size_t>;
        { sink.setPosition(position)      } -> std::same_as<T&>;
        { sink.writeBytes(source, length) } -> std::same_as<size_t>;
    };

    template <ByteSink Sink>
    class BinaryWriter
    {
    public:
        template <typename... Args>
            requires (std::constructible_from<Sink, Args...>)
        constexpr BinaryWriter(Args&&... args)
            : m_Sink(std::forward<Args>(args)...)
        {
        }

        [[nodiscard]]
        constexpr Sink& getSink()
        {
            return m_Sink;
        }

        [[nodiscard]]
        constexpr const Sink& getSink() const
        {
            return m_Sink;
        }

        [[nodiscard]]
        constexpr size_t getLength() const
        {
            return m_Sink.getLength();
        }

        [[nodiscard]]
        constexpr size_t getPosition() const
        {
            return m_Sink.getPosition();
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

        constexpr Sink& setPosition(size_t position)
        {
            return m_Sink.setPosition(position);
        }

        [[nodiscard]]
        constexpr size_t writeBytes(const uint8_t* bytes, size_t count)
        {
            return m_Sink.writeBytes(bytes, count);
        }

        template <typename T>
            requires (std::is_trivially_copyable_v<T>)
        [[nodiscard]]
        constexpr bool writeRaw(const T& object)
        {
            using buffer = std::array<uint8_t, sizeof(T)>;

            if (std::is_constant_evaluated())
            {
                const buffer source = std::bit_cast<buffer>(object);
                return this->writeBytes(source.data(), source.size()) == source.size();
            }
            else
            {
                return this->writeBytes(std::addressof(object), sizeof(T)) == sizeof(T);
            }
        }

        [[nodiscard]]
        constexpr bool write(const ConstBuffer& buffer, size_t count)
        {
            if (buffer.size() < count)
                return false;

            return this->writeBytes(buffer.data(), count) == count;
        }

    private:
        Sink m_Sink;
    };
}
