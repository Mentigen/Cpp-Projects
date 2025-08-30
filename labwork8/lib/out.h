#pragma once

#include <ostream>

template <typename Stream>
auto Out(Stream& stream) {
    return [&stream](auto&& range) {
        for (auto&& item : range) {
            stream << item << '\n';
        }
        return std::forward<decltype(range)>(range);
    };
}
