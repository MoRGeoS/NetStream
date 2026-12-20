#pragma once

#include <cstdint>
#include <concepts>
#include <algorithm>
#include <array>
#include <bit>

#include <NetStream/Reader.hpp>

namespace NetStream
{
    template <Source Source>
    class NetReader : public Reader<Source>
    {
    public:
        template <typename... Args>
        requires (std::constructible_from<Source, Args...>)
        constexpr NetReader(Args&&... args) : Reader<Source>(std::forward<Args>(args)...)
        {
        }

        template <std::endian Endian = std::endian::native, typename T>
        requires (std::is_trivially_copyable_v<T>)
        [[nodiscard]]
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

        template <typename T>
        requires (std::is_trivially_copyable_v<T>)
        [[nodiscard]]
        constexpr bool readLE(T& object)
        {
            return this->read<std::endian::little>(object);
        }

        template <typename T>
        requires (std::is_trivially_copyable_v<T>)
        [[nodiscard]]
        constexpr bool readBE(T& object)
        {
            return this->read<std::endian::big>(object);
        }
    };
}
