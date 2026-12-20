#pragma once

#include <cstdint>
#include <concepts>
#include <array>
#include <bit>

#include <NetStream/Buffer.hpp>

namespace NetStream
{
    template <typename T>
    concept Sink =
    requires (T& sink, const uint8_t* source, size_t length)
    {
        { sink.writeBytes(source, length) } -> std::same_as<size_t>;
    };

    template <Sink Sink>
    class Writer
    {
    public:
        template <typename... Args>
        requires (std::constructible_from<Sink, Args...>)
        constexpr Writer(Args&&... args) : m_Sink(std::forward<Args>(args)...)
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
