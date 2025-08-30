#pragma once

#include <optional>
#include <type_traits>

template <typename Key, typename Value>
struct KV {
    Key key;
    Value value;
    using key_type = Key;
    using value_type = Value;
    
    bool operator==(const KV& other) const {
        return key == other.key && value == other.value;
    }
};

template <typename Base, typename Joined>
struct JoinResult {
    Base base;
    std::optional<Joined> joined;
    
    bool operator==(const JoinResult& other) const {
        return base == other.base && joined == other.joined;
    }
};

template <typename T, typename F>
inline auto operator|(T&& value, F&& func) -> decltype(func(std::forward<T>(value))) {
    return func(std::forward<T>(value));
}

#include "transform.h"
#include "filter.h"
#include "as_data_flow.h"
#include "as_vector.h"
#include "write.h"
#include "drop_nullopt.h"
#include "split.h"
#include "dir.h"
#include "open_files.h"
#include "out.h"
#include "split_expected.h"
#include "aggregate_by_key.h"
#include "join.h"