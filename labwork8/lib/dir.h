#pragma once

#include <filesystem>
#include <stdexcept>

class Dir {
    std::filesystem::path path_;
    bool recursive_;

public:
    Dir(const char* path, bool recursive) : path_(path), recursive_(recursive) {
        if (!std::filesystem::is_directory(path_)) {
            throw std::runtime_error("Не директория: " + path_.string());
        }
    }

    class Iterator {
    public:
        using iterator_category = std::input_iterator_tag;
        using value_type = std::filesystem::path;
        using difference_type = std::ptrdiff_t;
        using pointer = const value_type*;
        using reference = const value_type&;

        Iterator(bool recursive, const std::filesystem::path& path) : is_recursive_(recursive) {
            if (is_recursive_) {
                rec_it_ = std::filesystem::recursive_directory_iterator(path);
            } else {
                dir_it_ = std::filesystem::directory_iterator(path);
            }
        }

        Iterator(bool recursive) : is_recursive_(recursive) {}

        Iterator& operator++() {
            if (is_recursive_) ++rec_it_; else ++dir_it_;
            return *this;
        }

        value_type operator*() const {
            return is_recursive_ ? rec_it_->path() : dir_it_->path();
        }

        bool operator!=(const Iterator& other) const {
            return is_recursive_ ? rec_it_ != other.rec_it_ : dir_it_ != other.dir_it_;
        }

        bool operator==(const Iterator& other) const {
            return !(*this != other);
        }

    private:
        std::filesystem::directory_iterator dir_it_;
        std::filesystem::recursive_directory_iterator rec_it_;
        bool is_recursive_;
    };

    auto begin() const { return Iterator(recursive_, path_); }
    auto end() const { return Iterator(recursive_); }
};
