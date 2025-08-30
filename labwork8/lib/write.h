#pragma once

#include <ostream>

template <typename Stream>
auto Write(Stream& stream, char delimiter) {
    return [&stream, delimiter](auto&& range) {
        for (auto&& item : range) {
            stream << item << delimiter;
        }
        return std::forward<decltype(range)>(range);
    };
}
