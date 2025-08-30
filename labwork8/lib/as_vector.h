#pragma once

#include <vector>
#include <iterator>

inline auto AsVector() {
    return [](auto&& range) {
        using value_type = std::decay_t<decltype(*std::begin(range))>;
        std::vector<value_type> result;
        for (auto&& item : range) {
            result.push_back(std::forward<decltype(item)>(item));
        }
        return result;
    };
}
