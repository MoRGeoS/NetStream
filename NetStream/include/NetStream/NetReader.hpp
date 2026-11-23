#pragma once

#include <cstdint>
#include <concepts>
#include <algorithm>
#include <array>
#include <bit>

#include <NetStream/BinaryReader.hpp>

namespace NetStream
{
    template <ByteSource Source>
    class NetReader : BinaryReader<Source>
    {
    public:
        template <typename... Args>
            requires (std::constructible_from<Source, Args...>)
        NetReader(Args&&... args)
            : BinaryReader<Source>(std::forward<Args>(args)...)
        {
        }

        template <std::endian Endian = std::endian::native, typename T>
            requires (std::is_trivially_copyable_v<T>)
        constexpr bool read(T& object)
        {
            using buffer = std::array<uint8_t, sizeof(T)>;

            buffer destination;
            if (this->readBytes(destination.data(), destination.size()) != destination.size())
                return false;

            if constexpr (Endian != std::endian::native)
            {
                std::ranges::reverse(destination);
            }
            object = std::bit_cast<T>(destination);

            return true;
        }
    };
}
