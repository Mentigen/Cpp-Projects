#pragma once

#include <optional>

template <typename Iter>
class DropNulloptAdapter {
    Iter begin_;
    Iter end_;

public:
    using value_type = typename std::remove_reference_t<decltype(**std::declval<Iter>())>;
    
    DropNulloptAdapter(Iter begin, Iter end) : begin_(begin), end_(end) {}

    class Iterator {
    public:
        using iterator_category = std::input_iterator_tag;
        using value_type = typename std::remove_reference_t<decltype(**std::declval<Iter>())>;
        using difference_type = typename std::iterator_traits<Iter>::difference_type;
        using pointer = value_type*;
        using reference = value_type&;

        Iterator(Iter it, Iter end_it) : current_(it), end_(end_it) { skipNullopt(); }
        auto operator*() const { return **current_; }
        Iterator& operator++() { ++current_; skipNullopt(); return *this; }
        bool operator!=(const Iterator& other) const { return current_ != other.current_; }
        bool operator==(const Iterator& other) const { return current_ == other.current_; }

    private:
        Iter current_;
        Iter end_;
        
        void skipNullopt() {
            while (current_ != end_ && !(*current_).has_value()) ++current_;
        }
    };

    auto begin() { return Iterator(begin_, end_); }
    auto end() { return Iterator(end_, end_); }
};

inline auto DropNullopt() {
    return [](auto&& range) {
        return DropNulloptAdapter(range.begin(), range.end());
    };
}
