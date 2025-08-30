#include <unrolled_list.h>

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <vector>

TEST(NodeSizeTests, MinimalNodeSize) {
    unrolled_list<int, 1> list;
    
    for (int i = 0; i < 10; ++i) {
        list.push_back(i);
    }
    
    EXPECT_EQ(list.size(), 10);
    
    std::vector<int> expected;
    for (int i = 0; i < 10; ++i) {
        expected.push_back(i);
    }
    
    EXPECT_THAT(list, ::testing::ElementsAreArray(expected));
    
    auto it = list.begin();
    for (int i = 0; i < 10; ++i) {
        EXPECT_EQ(*it, i);
        ++it;
    }
}

TEST(NodeSizeTests, LargeNodeSize) {
    unrolled_list<int, 1000> list;
    
    for (int i = 0; i < 2000; ++i) {
        list.push_back(i);
    }
    
    EXPECT_EQ(list.size(), 2000);
    
    std::vector<int> expected;
    for (int i = 0; i < 2000; ++i) {
        expected.push_back(i);
    }
    
    EXPECT_THAT(list, ::testing::ElementsAreArray(expected));
}

TEST(NodeSizeTests, InsertEraseSmallNode) {
    unrolled_list<int, 3> list; 
    
    for (int i = 0; i < 10; ++i) {
        list.push_back(i);
    }
    
    list.insert(list.begin(), -1);
    
    auto middle = list.begin();
    std::advance(middle, 5);
    list.insert(middle, 42);
    
    list.insert(list.end(), 100);
    
    std::vector<int> expected = {-1, 0, 1, 2, 3, 42, 4, 5, 6, 7, 8, 9, 100};
    EXPECT_THAT(list, ::testing::ElementsAreArray(expected));
    
    list.erase(list.begin());
    
    auto to_erase = list.begin();
    std::advance(to_erase, 5);
    list.erase(to_erase);
    
    auto last = list.end();
    --last;
    list.erase(last);
    
    expected = {0, 1, 2, 3, 42, 5, 6, 7, 8, 9};
    EXPECT_THAT(list, ::testing::ElementsAreArray(expected));
}

struct OperationCounter {
    static inline int copyCount = 0;
    static inline int moveCount = 0;
    static inline int destructionCount = 0;
    
    int value;
    
    OperationCounter() : value(0) {}
    
    explicit OperationCounter(int v) : value(v) {}
    
    OperationCounter(const OperationCounter& other) : value(other.value) {
        ++copyCount;
    }
    
    OperationCounter& operator=(const OperationCounter& other) {
        value = other.value;
        ++copyCount;
        return *this;
    }
    
    OperationCounter(OperationCounter&& other) noexcept : value(other.value) {
        ++moveCount;
        other.value = -1;
    }
    
    OperationCounter& operator=(OperationCounter&& other) noexcept {
        value = other.value;
        other.value = -1;
        ++moveCount;
        return *this;
    }
    
    ~OperationCounter() {
        ++destructionCount;
    }
    
    static void reset() {
        copyCount = 0;
        moveCount = 0;
        destructionCount = 0;
    }
};

TEST(NodeSizeTests, OperationComparisonSmallVsLargeNode) {
    int small_copy_count = 0;
    int small_move_count = 0;
    
    {
        OperationCounter::reset();
        unrolled_list<OperationCounter, 3> small_list;
        
        const int count = 1000;
        for (int i = 0; i < count; ++i) {
            small_list.push_back(OperationCounter(i));
        }
        
        small_copy_count = OperationCounter::copyCount;
        small_move_count = OperationCounter::moveCount;
        
        int i = 0;
        for (const auto& counter : small_list) {
            EXPECT_EQ(counter.value, i++);
        }
    }
    
    int small_destruction_count = OperationCounter::destructionCount;
    
    {
        OperationCounter::reset();
        unrolled_list<OperationCounter, 200> large_list;
        
        const int count = 1000;
        for (int i = 0; i < count; ++i) {
            large_list.push_back(OperationCounter(i));
        }
        
        int large_copy_count = OperationCounter::copyCount;
        int large_move_count = OperationCounter::moveCount;
        
        int i = 0;
        for (const auto& counter : large_list) {
            EXPECT_EQ(counter.value, i++);
        }
        
        EXPECT_GE(small_copy_count + small_move_count, large_copy_count + large_move_count);
    }
    
    int large_destruction_count = OperationCounter::destructionCount;
    
    EXPECT_EQ(small_destruction_count, 1000 * 2);
    EXPECT_EQ(large_destruction_count, 1000 * 2);
}

TEST(NodeSizeTests, PushFrontWithDifferentSizes) {
    unrolled_list<int, 5> small_list;
    
    for (int i = 0; i < 20; ++i) {
        small_list.push_front(i);
    }
    
    unrolled_list<int, 100> large_list;
    
    for (int i = 0; i < 20; ++i) {
        large_list.push_front(i);
    }
    
    std::vector<int> expected;
    for (int i = 19; i >= 0; --i) {
        expected.push_back(i);
    }
    
    EXPECT_THAT(small_list, ::testing::ElementsAreArray(expected));
    EXPECT_THAT(large_list, ::testing::ElementsAreArray(expected));
    
    for (int i = 0; i < 10; ++i) {
        small_list.pop_front();
        large_list.pop_front();
    }
    
    expected.clear();
    for (int i = 9; i >= 0; --i) {
        expected.push_back(i);
    }
    
    EXPECT_THAT(small_list, ::testing::ElementsAreArray(expected));
    EXPECT_THAT(large_list, ::testing::ElementsAreArray(expected));
}

TEST(NodeSizeTests, EraseWithDifferentSizes) {
    constexpr int small_size = 3;
    constexpr int large_size = 20;
    constexpr int element_count = 30;
    
    unrolled_list<int, small_size> small_list;
    unrolled_list<int, large_size> large_list;
    
    for (int i = 0; i < element_count; ++i) {
        small_list.push_back(i);
        large_list.push_back(i);
    }
    
    auto remove_every_third = [](auto& list) {
        auto it = list.begin();
        int count = 0;
        while (it != list.end()) {
            if (count % 3 == 0) {
                it = list.erase(it);
            } else {
                ++it;
            }
            ++count;
        }
    };
    
    remove_every_third(small_list);
    remove_every_third(large_list);
    
    EXPECT_EQ(small_list.size(), large_list.size());
    
    auto it_small = small_list.begin();
    auto it_large = large_list.begin();
    while (it_small != small_list.end() && it_large != large_list.end()) {
        EXPECT_EQ(*it_small, *it_large);
        ++it_small;
        ++it_large;
    }
}
