#pragma once

#include <iterator>
#include <optional>

namespace dechamps_cpputil
{

    template <typename Key, typename KeyValues>
    [[nodiscard]] auto Find(const Key& key, const KeyValues& keyValues) -> std::optional<decltype(std::begin(keyValues)->second)>
    {
        for (const auto& keyValue : keyValues)
        {
            if (keyValue.first == key)
            {
                return keyValue.second;
            }
        }
        return std::nullopt;
    }

}