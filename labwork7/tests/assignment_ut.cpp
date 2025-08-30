#include <unrolled_list.h>

#include <gtest/gtest.h>
#include <gmock/gmock.h>

TEST(UnrolledListAssignment, CopyAssignment) {
    unrolled_list<int> list1;
    for (int i = 0; i < 25; ++i) {
        list1.push_back(i);
    }
    
    unrolled_list<int> list2;
    for (int i = 100; i < 105; ++i) {
        list2.push_back(i);
    }
    
    list2 = list1;
    
    EXPECT_EQ(list2.size(), list1.size());
    
    auto it1 = list1.begin();
    auto it2 = list2.begin();
    while (it1 != list1.end() && it2 != list2.end()) {
        EXPECT_EQ(*it1, *it2);
        ++it1;
        ++it2;
    }
}

TEST(UnrolledListAssignment, MoveAssignment) {
    unrolled_list<int> list1;
    for (int i = 0; i < 25; ++i) {
        list1.push_back(i);
    }
    
    size_t list1Size = list1.size();
    std::vector<int> list1Values(list1.begin(), list1.end());
    
    unrolled_list<int> list2;
    for (int i = 100; i < 105; ++i) {
        list2.push_back(i);
    }
    
    list2 = std::move(list1);
    
    EXPECT_EQ(list2.size(), list1Size);
    EXPECT_THAT(list2, ::testing::ElementsAreArray(list1Values));
    EXPECT_EQ(list1.size(), 0);
}

TEST(UnrolledListAssignment, InitializerListAssignment) {
    unrolled_list<int> list;
    for (int i = 0; i < 5; ++i) {
        list.push_back(i);
    }
    
    std::initializer_list<int> init = {1, 2, 3, 4, 5};
    list = init;
    
    EXPECT_EQ(list.size(), 5);
    
    int expected[] = {1, 2, 3, 4, 5};
    int index = 0;
    for (auto it = list.begin(); it != list.end(); ++it, ++index) {
        EXPECT_EQ(*it, expected[index]);
    }
}

TEST(UnrolledListAssignment, SelfCopyAssignment) {
    unrolled_list<int> list;
    for (int i = 0; i < 10; ++i) {
        list.push_back(i);
    }
    
    size_t originalSize = list.size();
    auto originalValues = std::vector<int>(list.begin(), list.end());
    
    list = list;
    
    EXPECT_EQ(list.size(), originalSize);
    EXPECT_THAT(list, ::testing::ElementsAreArray(originalValues));
}

TEST(UnrolledListAssignment, SelfMoveAssignment) {
    unrolled_list<int> list;
    for (int i = 0; i < 10; ++i) {
        list.push_back(i);
    }
    
    size_t originalSize = list.size();
    auto originalValues = std::vector<int>(list.begin(), list.end());
    
    list = std::move(list);
    
    EXPECT_FALSE(list.empty());
    EXPECT_EQ(list.size(), originalSize);
    
    std::vector<int> newValues(list.begin(), list.end());
    EXPECT_EQ(newValues.size(), originalValues.size());
}

TEST(UnrolledListAssignment, DifferentNodeSizes) {
    unrolled_list<int, 5> small;
    for (int i = 0; i < 50; ++i) {
        small.push_back(i);
    }
    
    unrolled_list<int, 15> large;
    for (int i = 100; i < 110; ++i) {
        large.push_back(i);
    }
    
    large = small;
    
    EXPECT_EQ(large.size(), small.size());
    
    auto it1 = small.begin();
    auto it2 = large.begin();
    while (it1 != small.end() && it2 != large.end()) {
        EXPECT_EQ(*it1, *it2);
        ++it1;
        ++it2;
    }
}

class CopyTracker {
public:
    static int copyCount;
    static int moveCount;
    
    int value;
    
    CopyTracker(int v) : value(v) {}
    
    CopyTracker(const CopyTracker& other) : value(other.value) {
        ++copyCount;
    }
    
    CopyTracker(CopyTracker&& other) noexcept : value(other.value) {
        ++moveCount;
        other.value = -1;
    }
    
    CopyTracker& operator=(const CopyTracker& other) {
        value = other.value;
        ++copyCount;
        return *this;
    }
    
    CopyTracker& operator=(CopyTracker&& other) noexcept {
        value = other.value;
        other.value = -1;
        ++moveCount;
        return *this;
    }
    
    bool operator==(const CopyTracker& other) const {
        return value == other.value;
    }
};

int CopyTracker::copyCount = 0;
int CopyTracker::moveCount = 0;

TEST(UnrolledListAssignment, CopyTrackingAssignment) {
    CopyTracker::copyCount = 0;
    CopyTracker::moveCount = 0;
    
    unrolled_list<CopyTracker> list1;
    for (int i = 0; i < 5; ++i) {
        list1.push_back(CopyTracker(i));
    }
    
    unrolled_list<CopyTracker> list2;
    list2 = list1;
    
    EXPECT_GT(CopyTracker::copyCount, 0);
    
    auto it1 = list1.begin();
    auto it2 = list2.begin();
    while (it1 != list1.end() && it2 != list2.end()) {
        EXPECT_EQ(it1->value, it2->value);
        ++it1;
        ++it2;
    }
}

TEST(UnrolledListAssignment, MoveTrackingAssignment) {
    CopyTracker::copyCount = 0;
    CopyTracker::moveCount = 0;
    
    unrolled_list<CopyTracker> list1;
    for (int i = 0; i < 5; ++i) {
        list1.push_back(CopyTracker(i));
    }
    
    unrolled_list<CopyTracker> list2;
    list2 = std::move(list1);
    
    EXPECT_EQ(list1.size(), 0);
    EXPECT_EQ(list2.size(), 5);
}
