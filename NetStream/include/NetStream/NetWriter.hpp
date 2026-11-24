#pragma once

#include <cstdint>
#include <concepts>
#include <algorithm>
#include <array>
#include <bit>

#include <NetStream/BinaryWriter.hpp>

namespace NetStream
{
    template <ByteSink Sink>
    class NetWriter : public BinaryWriter<Sink>
    {
    public:
        template <typename... Args>
            requires (std::constructible_from<Sink, Args...>)
        constexpr NetWriter(Args&&... args)
            : BinaryWriter<Sink>(std::forward<Args>(args)...)
        {
        }

        template <std::endian Endian = std::endian::native, typename T>
            requires (std::is_trivially_copyable_v<T>)
        [[nodiscard]]
        constexpr bool write(const T& object)
        {
            using buffer = std::array<uint8_t, sizeof(T)>;

            buffer source = std::bit_cast<buffer>(object);
            if constexpr (Endian != std::endian::native)
            {
                std::ranges::reverse(source);
            }

            return this->writeBytes(source.data(), source.size()) == source.size();
        }

        template <typename T>
            requires (std::is_trivially_copyable_v<T>)
        [[nodiscard]]
        constexpr bool writeLE(const T& object)
        {
            return this->write<std::endian::little>(object);
        }

        template <typename T>
            requires (std::is_trivially_copyable_v<T>)
        [[nodiscard]]
        constexpr bool writeBE(const T& object)
        {
            return this->write<std::endian::big>(object);
        }
    };
}
