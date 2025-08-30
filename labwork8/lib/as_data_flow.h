#pragma once

#include <iterator>
#include <type_traits>

template <typename Container>
class AsDataFlowAdapter {
    const Container& container_;

public:
    using value_type = typename Container::value_type;

    explicit AsDataFlowAdapter(const Container& container)
        : container_(container) {}

    auto begin() const { return container_.begin(); }
    auto end() const { return container_.end(); }
};

auto AsDataFlow(auto&& container) {
    return AsDataFlowAdapter<std::remove_reference_t<decltype(container)>>(container);
}
