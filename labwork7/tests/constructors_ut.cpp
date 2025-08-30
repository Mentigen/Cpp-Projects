#include <unrolled_list.h>

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <vector>

TEST(UnrolledListConstructors, DefaultConstructor) {
    unrolled_list<int> list;
    EXPECT_EQ(list.size(), 0);
    EXPECT_TRUE(list.empty());
}

TEST(UnrolledListConstructors, SizeValueConstructor) {
    const size_t count = 10;
    const int value = 42;
    unrolled_list<int> list(count, value);
    
    EXPECT_EQ(list.size(), count);
    for (const auto& item : list) {
        EXPECT_EQ(item, value);
    }
}

TEST(UnrolledListConstructors, SizeConstructor) {
    const size_t count = 10;
    unrolled_list<int> list(count);
    
    EXPECT_EQ(list.size(), count);
    for (const auto& item : list) {
        EXPECT_EQ(item, 0);
    }
}

TEST(UnrolledListConstructors, InitializerListConstructor) {
    std::initializer_list<int> init = {1, 2, 3, 4, 5};
    unrolled_list<int> list(init);
    
    EXPECT_EQ(list.size(), init.size());
    EXPECT_THAT(list, ::testing::ElementsAreArray(init));
}

TEST(UnrolledListConstructors, IteratorConstructor) {
    std::vector<int> vec = {1, 2, 3, 4, 5};
    unrolled_list<int> list(vec.begin(), vec.end());
    
    EXPECT_EQ(list.size(), vec.size());
    EXPECT_THAT(list, ::testing::ElementsAreArray(vec));
}

TEST(UnrolledListConstructors, CopyConstructor) {
    unrolled_list<int> original;
    for (int i = 0; i < 100; ++i) {
        original.push_back(i);
    }
    
    unrolled_list<int> copy(original);
    
    EXPECT_EQ(copy.size(), original.size());
    auto it1 = original.begin();
    auto it2 = copy.begin();
    while (it1 != original.end() && it2 != copy.end()) {
        EXPECT_EQ(*it1, *it2);
        ++it1;
        ++it2;
    }
}

TEST(UnrolledListConstructors, MoveConstructor) {
    unrolled_list<int> original;
    for (int i = 0; i < 100; ++i) {
        original.push_back(i);
    }
    
    size_t originalSize = original.size();
    unrolled_list<int> moved(std::move(original));
    
    EXPECT_EQ(moved.size(), originalSize);
    EXPECT_EQ(original.size(), 0);
}

template<typename T>
class CountingAllocator {
public:
    using value_type = T;
    using pointer = T*;
    using const_pointer = const T*;
    using reference = T&;
    using const_reference = const T&;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    
    template<typename U>
    struct rebind {
        using other = CountingAllocator<U>;
    };
    
    static int allocationCount;
    
    CountingAllocator() noexcept = default;
    
    template<typename U>
    CountingAllocator(const CountingAllocator<U>&) noexcept {}
    
    pointer allocate(size_type n) {
        ++allocationCount;
        return static_cast<pointer>(::operator new(n * sizeof(T)));
    }
    
    void deallocate(pointer p, size_type n) noexcept {
        ::operator delete(p);
    }
    
    bool operator==(const CountingAllocator&) const noexcept {
        return true;
    }
    
    bool operator!=(const CountingAllocator&) const noexcept {
        return false;
    }
};

template<typename T>
int CountingAllocator<T>::allocationCount = 0;

TEST(UnrolledListConstructors, AllocatorConstructor) {
    CountingAllocator<int>::allocationCount = 0;
    CountingAllocator<int> alloc;
    unrolled_list<int, 10, CountingAllocator<int>> list(alloc);
    
    EXPECT_GT(CountingAllocator<int>::allocationCount, 0);
}

TEST(UnrolledListConstructors, CopyWithAllocatorConstructor) {
    unrolled_list<int> original;
    for (int i = 0; i < 10; ++i) {
        original.push_back(i);
    }
    
    CountingAllocator<int> alloc;
    unrolled_list<int, 10, CountingAllocator<int>> copy(original, alloc);
    
    EXPECT_EQ(copy.size(), original.size());
    
    auto it1 = original.begin();
    auto it2 = copy.begin();
    while (it1 != original.end() && it2 != copy.end()) {
        EXPECT_EQ(*it1, *it2);
        ++it1;
        ++it2;
    }
}

TEST(UnrolledListConstructors, MoveWithAllocatorConstructor) {
    unrolled_list<int> original;
    for (int i = 0; i < 10; ++i) {
        original.push_back(i);
    }
    
    size_t originalSize = original.size();
    CountingAllocator<int> alloc;
    unrolled_list<int, 10, CountingAllocator<int>> moved(std::move(original), alloc);
    
    EXPECT_EQ(moved.size(), originalSize);
}
