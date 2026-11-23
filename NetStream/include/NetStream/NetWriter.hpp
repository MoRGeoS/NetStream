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
    class NetWriter : BinaryWriter<Sink>
    {
    public:
        template <typename... Args>
            requires (std::constructible_from<Sink, Args...>)
        NetWriter(Args&&... args)
            : BinaryWriter<Sink>(std::forward<Args>(args)...)
        {
        }

        template <std::endian Endian = std::endian::native, typename T>
            requires (std::is_trivially_copyable_v<T>)
        bool write(const T& object)
        {
            using buffer = std::array<uint8_t, sizeof(T)>;

            buffer source = std::bit_cast<buffer>(object);
            if constexpr (Endian != std::endian::native)
            {
                std::ranges::reverse(source);
            }

            return this->writeBytes(source.data(), source.size()) == source.size();
        }
    };
}
