#pragma once

#include <unordered_map>
#include <vector>

template <typename Iter, typename Init, typename Accumulator, typename KeyExtractor>
class AggregateByKeyAdapter {
    using KeyType = decltype(std::declval<KeyExtractor>()(*std::declval<Iter>()));
    using ValueType = std::decay_t<Init>;
    using ResultPair = std::pair<KeyType, ValueType>;
    
    std::vector<ResultPair> result_;

public:
    using value_type = ResultPair;

    AggregateByKeyAdapter(Iter begin, Iter end, Init init, 
                         Accumulator accumulator, KeyExtractor key_extractor) {
        std::unordered_map<KeyType, size_t> key_positions;
        
        for (auto it = begin; it != end; ++it) {
            auto key = key_extractor(*it);
            auto [map_it, is_new] = key_positions.try_emplace(key, result_.size());
            
            if (is_new) {
                result_.emplace_back(key, ValueType{init});
            }
            
            accumulator(*it, result_[map_it->second].second);
        }
    }

    auto begin() const { return result_.begin(); }
    auto end() const { return result_.end(); }
};

template <typename Init, typename Accumulator, typename KeyExtractor>
auto AggregateByKey(Init init, Accumulator accumulator, KeyExtractor key_extractor) {
    return [init = std::move(init), 
            accumulator = std::move(accumulator), 
            key_extractor = std::move(key_extractor)](auto&& range) {
        return AggregateByKeyAdapter(
            range.begin(), range.end(),
            init, accumulator, key_extractor);
    };
}
