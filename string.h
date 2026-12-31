#pragma once

#include "find.h"

#include <initializer_list>
#include <ostream>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace dechamps_cpputil
{

    struct DefaultRender
    {
        template <typename T>
        [[nodiscard]] constexpr auto operator()(T&& val) const
        {
            return std::forward<T>(val);
        }
    };

    struct CharAsNumber
    {
        template <typename T>
        [[nodiscard]] constexpr auto operator()(T&& value) const
        {
            return +std::forward<T>(value);
        }
    };

    template <typename Items, typename Render = DefaultRender>
    void JoinStream(const Items& items, std::string_view delimiter, std::ostream& result, Render render = Render{})
    {
        auto it{ std::begin(items) };
        if (it == std::end(items))
        {
            return;
        }
        for (;;)
        {
            result << render(*it);
            if (++it == std::end(items))
            {
                break;
            }
            result << delimiter;
        }
    }
    template <typename Items, typename Render = DefaultRender>
    [[nodiscard]] std::string Join(const Items& items, std::string_view delimiter, Render render = Render{})
    {
        std::stringstream result{};
        JoinStream(items, delimiter, result, render);
        return result.str();
    }

    template <typename Enum, typename Render = DefaultRender>
    [[nodiscard]] std::string EnumToString(const Enum value, std::initializer_list<std::pair<Enum, std::string_view>> enumStrings, Render renderValue = Render{})
    {
        std::stringstream result{};
        result << renderValue(value);
        const auto string{ Find(value, enumStrings) };
        if (string)
        {
            result << " [" << *string << "]";
        }
        return result.str();
    }

    template <typename Bitfield>
    [[nodiscard]] std::string BitfieldToString(const Bitfield bitfield, std::initializer_list<std::pair<Bitfield, std::string_view>> bitStrings)
    {
        std::vector<std::string_view> bits{};
        std::stringstream result{};
        result << bitfield;
        for (const auto& bitString : bitStrings)
        {
            if (bitfield & bitString.first)
            {
                bits.push_back(bitString.second);
            }
        }
        if (!bits.empty())
        {
            result << " [";
            JoinStream(bits, ", ", result);
            result << "]";
        }
        return result.str();
    }

}
