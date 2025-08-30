#pragma once

#include <fstream>
#include <filesystem>
#include <memory>

template <typename Iter>
class OpenFilesAdapter {
    Iter begin_;
    Iter end_;

public:
    using value_type = std::ifstream;

    OpenFilesAdapter(Iter begin, Iter end) : begin_(begin), end_(end) {}

    class Iterator {
    public:
        using iterator_category = std::input_iterator_tag;
        using value_type = std::ifstream;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type*;
        using reference = value_type&;

        Iterator(Iter it, Iter end_it) : current_(it), end_(end_it) { openCurrentFile(); }
        std::ifstream& operator*() { return *current_file_; }
        Iterator& operator++() { ++current_; openCurrentFile(); return *this; }
        bool operator!=(const Iterator& other) const { return current_ != other.current_; }
        bool operator==(const Iterator& other) const { return current_ == other.current_; }

    private:
        Iter current_;
        Iter end_;
        std::shared_ptr<std::ifstream> current_file_;

        void openCurrentFile() {
            if (current_ != end_) {
                current_file_ = std::make_shared<std::ifstream>(*current_);
                if (!current_file_->is_open()) {
                    throw std::runtime_error("Не удалось открыть файл: " + (*current_).string());
                }
            } else {
                current_file_.reset();
            }
        }
    };

    auto begin() { return Iterator(begin_, end_); }
    auto end() { return Iterator(end_, end_); }
};

inline auto OpenFiles() {
    return [](auto&& range) {
        return OpenFilesAdapter(range.begin(), range.end());
    };
}
