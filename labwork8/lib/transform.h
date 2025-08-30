#pragma once

#include <iterator>

template <typename Iter, typename Func>
class TransformAdapter {
    Iter begin_;
    Iter end_;
    Func func_;

public:
    using value_type = decltype(std::declval<Func>()(std::declval<typename std::iterator_traits<Iter>::value_type>()));

    TransformAdapter(Iter begin, Iter end, Func func)
        : begin_(begin), end_(end), func_(func) {}

    class Iterator {
    public:
        using iterator_category = std::input_iterator_tag;
        using value_type = decltype(std::declval<Func>()(std::declval<typename std::iterator_traits<Iter>::value_type>()));
        using difference_type = typename std::iterator_traits<Iter>::difference_type;
        using pointer = value_type*;
        using reference = value_type&;

        Iterator(Iter it, Func& func) : current_(it), func_(func) {}
        auto operator*() const { return func_(*current_); }
        Iterator& operator++() { ++current_; return *this; }
        bool operator!=(const Iterator& other) const { return current_ != other.current_; }
        bool operator==(const Iterator& other) const { return current_ == other.current_; }

    private:
        Iter current_;
        Func& func_;
    };

    auto begin() { return Iterator(begin_, func_); }
    auto end() { return Iterator(end_, func_); }
};

template <typename Func>
auto Transform(Func func) {
    return [func = std::move(func)](auto&& range) {
        return TransformAdapter(range.begin(), range.end(), func);
    };
}
