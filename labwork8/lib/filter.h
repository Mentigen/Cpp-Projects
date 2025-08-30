#pragma once

#include <iterator>

template <typename Iter, typename Pred>
class FilterAdapter {
    Iter begin_;
    Iter end_;
    Pred pred_;

public:
    using value_type = typename std::iterator_traits<Iter>::value_type;

    FilterAdapter(Iter begin, Iter end, Pred pred)
        : begin_(begin), end_(end), pred_(pred) {}

    class Iterator {
    public:
        using iterator_category = std::input_iterator_tag;
        using value_type = typename std::iterator_traits<Iter>::value_type;
        using difference_type = typename std::iterator_traits<Iter>::difference_type;
        using pointer = typename std::iterator_traits<Iter>::pointer;
        using reference = typename std::iterator_traits<Iter>::reference;

        Iterator(Iter it, Iter end_it, Pred& pred)
            : current_(it), end_(end_it), pred_(pred) {
            skipNonMatching();
        }

        auto operator*() const { return *current_; }
        Iterator& operator++() { ++current_; skipNonMatching(); return *this; }
        bool operator!=(const Iterator& other) const { return current_ != other.current_; }
        bool operator==(const Iterator& other) const { return current_ == other.current_; }

    private:
        Iter current_;
        Iter end_;
        Pred& pred_;

        void skipNonMatching() {
            while (current_ != end_ && !pred_(*current_)) ++current_;
        }
    };

    auto begin() { return Iterator(begin_, end_, pred_); }
    auto end() { return Iterator(end_, end_, pred_); }
};

template <typename Pred>
auto Filter(Pred pred) {
    return [pred = std::move(pred)](auto&& range) {
        return FilterAdapter(range.begin(), range.end(), pred);
    };
}
