#pragma once

#include <string>
#include <sstream>
#include <fstream>

template <typename Iter>
class SplitAdapter {
    Iter begin_;
    Iter end_;
    std::string delimiters_;

public:
    using value_type = std::string;

    SplitAdapter(Iter begin, Iter end, std::string delimiters)
        : begin_(begin), end_(end), delimiters_(delimiters) {}

    class Iterator {
    public:
        using iterator_category = std::input_iterator_tag;
        using value_type = std::string;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type*;
        using reference = value_type&;

        Iterator(Iter iter, Iter end, const std::string& delims)
            : current_(iter), end_(end), delimiters_(delims) {
            if (current_ != end_) {
                loadStream();
                findNextToken();
            }
        }

        Iterator(Iter end) : current_(end), end_(end) {}

        value_type operator*() const { return current_token_; }
        Iterator& operator++() { findNextToken(); return *this; }
        bool operator!=(const Iterator& other) const {
            return current_ != other.current_ || (current_ != end_ && token_position_ != other.token_position_);
        }
        bool operator==(const Iterator& other) const { return !(*this != other); }

    private:
        Iter current_;
        Iter end_;
        std::string delimiters_;
        std::string stream_content_;
        size_t position_ = 0;
        std::string current_token_;
        size_t token_position_ = 0;

        void loadStream() {
            stream_content_.clear();
            
            if constexpr (std::is_same_v<decltype(*current_), std::ifstream&>) {
                auto& file = *current_;
                file.clear(); file.seekg(0);
                stream_content_.assign(std::istreambuf_iterator<char>(file), {});
            }
            else if constexpr (std::is_same_v<std::remove_const_t<std::remove_reference_t<decltype(*current_)>>, 
                                            std::stringstream> || 
                             std::is_same_v<std::remove_const_t<std::remove_reference_t<decltype(*current_)>>, 
                                             std::basic_stringstream<char>>) {
                auto& ss = const_cast<std::remove_const_t<std::remove_reference_t<decltype(*current_)>>&>(*current_);
                ss.clear(); ss.seekg(0);
                stream_content_ = ss.str();
            }
            else if constexpr (std::is_convertible_v<decltype(*current_), std::string>) {
                stream_content_ = *current_;
            }
            else {
                std::ostringstream oss;
                if constexpr (std::is_pointer_v<decltype(*current_)>) {
                    if (*current_) oss << **current_;
                } else {
                    oss << *current_;
                }
                stream_content_ = oss.str();
            }
            position_ = 0;
        }

        void findNextToken() {
            if (position_ >= stream_content_.size()) {
                if (++current_ != end_) {
                    ++token_position_;
                    loadStream();
                    findNextToken();
                }
                return;
            }

            current_token_.clear();
            size_t token_start = position_;
            
            while (position_ < stream_content_.size()) {
                if (delimiters_.find(stream_content_[position_]) != std::string::npos) {
                    current_token_ = stream_content_.substr(token_start, position_ - token_start);
                    ++position_;
                    return;
                }
                ++position_;
            }

            if (token_start < stream_content_.size()) {
                current_token_ = stream_content_.substr(token_start);
                return;
            }

            if (++current_ != end_) {
                ++token_position_;
                loadStream();
                findNextToken();
            }
        }
    };

    auto begin() { return Iterator(begin_, end_, delimiters_); }
    auto end() { return Iterator(end_); }
};

inline auto Split(const std::string& delimiters) {
    return [delimiters](auto&& range) {
        return SplitAdapter(range.begin(), range.end(), delimiters);
    };
}
