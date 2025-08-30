#pragma once

#include <expected>
#include <utility>

template <typename Iter, bool IsExpected>
class ExpectedFlow {
private:
    Iter begin_;
    Iter end_;

public:
    ExpectedFlow(Iter begin, Iter end) : begin_(begin), end_(end) {}

    class Iterator {
    public:
        using iterator_category = std::input_iterator_tag;
        using value_type = std::conditional_t<IsExpected,
            std::remove_reference_t<decltype(std::declval<decltype(*std::declval<Iter>())>().value())>,
            std::remove_reference_t<decltype(std::declval<decltype(*std::declval<Iter>())>().error())>>;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type*;
        using reference = value_type&;

        Iterator(Iter it, Iter end_it) : current_(it), end_(end_it) { skip(); }

        value_type operator*() const {
            if constexpr (IsExpected) return (*current_).value();
            else return (*current_).error();
        }

        Iterator& operator++() { ++current_; skip(); return *this; }
        bool operator!=(const Iterator& other) const { return current_ != other.current_; }
        bool operator==(const Iterator& other) const { return current_ == other.current_; }

    private:
        Iter current_;
        Iter end_;

        void skip() {
            while (current_ != end_ && IsExpected != (*current_).has_value())
                ++current_;
        }
    };

    auto begin() { return Iterator(begin_, end_); }
    auto end() { return Iterator(end_, end_); }
};

template <typename Iter>
class SplitExpectedAdapter {
    Iter begin_;
    Iter end_;

public:
    SplitExpectedAdapter(Iter begin, Iter end) : begin_(begin), end_(end) {}

    auto Split() {
        return std::make_pair(
            ExpectedFlow<Iter, false>{begin_, end_},
            ExpectedFlow<Iter, true>{begin_, end_}
        );
    }
};

template <typename F = void>
auto SplitExpected(F = F{}) {
    return [](auto&& range) {
        return SplitExpectedAdapter(range.begin(), range.end()).Split();
    };
}
