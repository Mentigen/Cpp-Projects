#pragma once

#include <unordered_map>
#include <vector>
#include <functional>
#include <optional>

template <typename Key, typename LeftVal, typename RightVal>
class BaseJoinAdapter {
protected:
    using ResultType = JoinResult<LeftVal, RightVal>;
    std::vector<ResultType> result_;

public:
    using value_type = ResultType;

    auto begin() const { return result_.begin(); }
    auto end() const { return result_.end(); }
};

template <typename LeftIter, typename RightIter>
class JoinKVAdapter {
private:
    using KeyType = typename std::decay_t<decltype(*std::declval<LeftIter>())>::key_type;
    using LeftValType = typename std::decay_t<decltype(*std::declval<LeftIter>())>::value_type;
    using RightValType = typename std::decay_t<decltype(*std::declval<RightIter>())>::value_type;
    
    std::vector<JoinResult<LeftValType, RightValType>> result_;

public:
    using value_type = JoinResult<LeftValType, RightValType>;

    JoinKVAdapter(LeftIter left_begin, LeftIter left_end,
                 RightIter right_begin, RightIter right_end) {
        std::unordered_multimap<KeyType, RightValType> right_map;
        for (auto it = right_begin; it != right_end; ++it) {
            right_map.emplace(it->key, it->value);
        }

        for (auto left_it = left_begin; left_it != left_end; ++left_it) {
            auto left_val = left_it->value;
            auto key = left_it->key;
            auto range = right_map.equal_range(key);

            if (range.first != range.second) {
                for (auto right_it = range.first; right_it != range.second; ++right_it) {
                    result_.emplace_back(JoinResult<LeftValType, RightValType>{left_val, right_it->second});
                }
            } else {
                result_.emplace_back(JoinResult<LeftValType, RightValType>{left_val, std::nullopt});
            }
        }
    }

    auto begin() const { return result_.begin(); }
    auto end() const { return result_.end(); }
};

template <typename LeftIter, typename RightIter, typename LeftKeyExtractor, typename RightKeyExtractor>
class JoinAdapter {
private:
    using KeyType = std::decay_t<decltype(std::declval<LeftKeyExtractor>()(std::declval<typename std::iterator_traits<LeftIter>::value_type>()))>;
    using LeftValType = typename std::iterator_traits<LeftIter>::value_type;
    using RightValType = typename std::iterator_traits<RightIter>::value_type;
    
    std::vector<JoinResult<LeftValType, RightValType>> result_;

public:
    using value_type = JoinResult<LeftValType, RightValType>;

    JoinAdapter(LeftIter left_begin, LeftIter left_end, 
                RightIter right_begin, RightIter right_end,
                LeftKeyExtractor left_key_extractor, 
                RightKeyExtractor right_key_extractor) {
        std::unordered_multimap<KeyType, RightValType> right_map;
        for (auto it = right_begin; it != right_end; ++it) {
            right_map.emplace(right_key_extractor(*it), *it);
        }

        for (auto left_it = left_begin; left_it != left_end; ++left_it) {
            auto left_val = *left_it;
            auto key = left_key_extractor(*left_it);
            auto range = right_map.equal_range(key);

            if (range.first != range.second) {
                for (auto right_it = range.first; right_it != range.second; ++right_it) {
                    result_.emplace_back(JoinResult<LeftValType, RightValType>{left_val, right_it->second});
                }
            } else {
                result_.emplace_back(JoinResult<LeftValType, RightValType>{left_val, std::nullopt});
            }
        }
    }

    auto begin() const { return result_.begin(); }
    auto end() const { return result_.end(); }
};

template <typename RightRange>
auto Join(RightRange&& right_range) {
    return [right_range = std::forward<RightRange>(right_range)]
           (auto&& left_range) {
        return JoinKVAdapter(left_range.begin(), left_range.end(), 
                           right_range.begin(), right_range.end());
    };
}

template <typename RightRange, typename LeftKeyExtractor, typename RightKeyExtractor>
auto Join(RightRange&& right_range, 
          LeftKeyExtractor left_key_extractor, 
          RightKeyExtractor right_key_extractor) {
    return [right_range = std::forward<RightRange>(right_range),
            left_key_extractor = std::move(left_key_extractor),
            right_key_extractor = std::move(right_key_extractor)]
           (auto&& left_range) {
        return JoinAdapter(
            left_range.begin(), left_range.end(), 
            right_range.begin(), right_range.end(),
            left_key_extractor, right_key_extractor);
    };
}
