#include <unrolled_list.h>

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <algorithm>

TEST(UnrolledListIterators, ForwardIteration) {
    unrolled_list<int> list;
    for (int i = 0; i < 100; ++i) {
        list.push_back(i);
    }
    
    int expected = 0;
    for (auto it = list.begin(); it != list.end(); ++it) {
        EXPECT_EQ(*it, expected++);
    }
    EXPECT_EQ(expected, 100);
}

TEST(UnrolledListIterators, EmptyList) {
    unrolled_list<int> list;
    EXPECT_EQ(list.begin(), list.end());
}

TEST(UnrolledListIterators, ConstIterator) {
    unrolled_list<int> list;
    for (int i = 0; i < 10; ++i) {
        list.push_back(i);
    }
    
    const unrolled_list<int>& const_list = list;
    
    int expected = 0;
    for (auto it = const_list.begin(); it != const_list.end(); ++it) {
        EXPECT_EQ(*it, expected++);
    }
    EXPECT_EQ(expected, 10);
}

TEST(UnrolledListIterators, CIterator) {
    unrolled_list<int> list;
    for (int i = 0; i < 10; ++i) {
        list.push_back(i);
    }
    
    int expected = 0;
    for (auto it = list.cbegin(); it != list.cend(); ++it) {
        EXPECT_EQ(*it, expected++);
    }
    EXPECT_EQ(expected, 10);
}

TEST(UnrolledListIterators, ReverseIteration) {
    unrolled_list<int> list;
    for (int i = 0; i < 100; ++i) {
        list.push_back(i);
    }
    
    int expected = 99;
    for (auto it = list.rbegin(); it != list.rend(); ++it) {
        EXPECT_EQ(*it, expected--);
    }
    EXPECT_EQ(expected, -1);
}

TEST(UnrolledListIterators, ConstReverseIterator) {
    unrolled_list<int> list;
    for (int i = 0; i < 10; ++i) {
        list.push_back(i);
    }
    
    const unrolled_list<int>& const_list = list;
    
    int expected = 9;
    for (auto it = const_list.rbegin(); it != const_list.rend(); ++it) {
        EXPECT_EQ(*it, expected--);
    }
    EXPECT_EQ(expected, -1);
}

TEST(UnrolledListIterators, CReverseIterator) {
    unrolled_list<int> list;
    for (int i = 0; i < 10; ++i) {
        list.push_back(i);
    }
    
    int expected = 9;
    for (auto it = list.crbegin(); it != list.crend(); ++it) {
        EXPECT_EQ(*it, expected--);
    }
    EXPECT_EQ(expected, -1);
}

TEST(UnrolledListIterators, IteratorIncrementDecrement) {
    unrolled_list<int> list;
    for (int i = 0; i < 5; ++i) {
        list.push_back(i);
    }
    
    auto it = list.begin();
    EXPECT_EQ(*it, 0);
    
    ++it;
    EXPECT_EQ(*it, 1);
    
    it++;
    EXPECT_EQ(*it, 2);
    
    --it;
    EXPECT_EQ(*it, 1);
    
    it--;
    EXPECT_EQ(*it, 0);
}

TEST(UnrolledListIterators, IteratorArrowOperator) {
    struct TestStruct {
        int value;
        TestStruct(int v) : value(v) {}
    };
    
    unrolled_list<TestStruct> list;
    for (int i = 0; i < 5; ++i) {
        list.push_back(TestStruct(i));
    }
    
    auto it = list.begin();
    EXPECT_EQ(it->value, 0);
    
    ++it;
    EXPECT_EQ(it->value, 1);
}

TEST(UnrolledListIterators, IteratorToConstIterator) {
    unrolled_list<int> list;
    for (int i = 0; i < 5; ++i) {
        list.push_back(i);
    }
    
    auto it = list.begin();
    std::advance(it, 2);
    
    unrolled_list<int>::const_iterator const_it = it;
    EXPECT_EQ(*const_it, 2);
}

TEST(UnrolledListIterators, STLAlgorithms) {
    unrolled_list<int> list;
    for (int i = 0; i < 10; ++i) {
        list.push_back(i);
    }
    
    auto it = std::find(list.begin(), list.end(), 5);
    EXPECT_NE(it, list.end());
    EXPECT_EQ(*it, 5);
    
    int count = std::count_if(list.begin(), list.end(), [](int val) { return val % 2 == 0; });
    EXPECT_EQ(count, 5);
    
    auto fifth = list.begin();
    std::advance(fifth, 5);
    std::reverse(list.begin(), fifth);
    
    std::vector<int> expected = {4, 3, 2, 1, 0, 5, 6, 7, 8, 9};
    EXPECT_THAT(list, ::testing::ElementsAreArray(expected));
}

TEST(UnrolledListIterators, IteratorComparison) {
    unrolled_list<int> list;
    for (int i = 0; i < 5; ++i) {
        list.push_back(i);
    }
    
    auto it1 = list.begin();
    auto it2 = list.begin();
    EXPECT_TRUE(it1 == it2);
    EXPECT_FALSE(it1 != it2);
    
    ++it2;
    EXPECT_FALSE(it1 == it2);
    EXPECT_TRUE(it1 != it2);
}

TEST(UnrolledListIterators, IterationWithModification) {
    unrolled_list<int> list;
    for (int i = 0; i < 10; ++i) {
        list.push_back(i);
    }
    
    auto it = list.begin();
    while (it != list.end()) {
        if (*it % 2 == 0) {
            it = list.erase(it);
        } else {
            ++it;
        }
    }
    
    std::vector<int> expected = {1, 3, 5, 7, 9};
    EXPECT_THAT(list, ::testing::ElementsAreArray(expected));
}

TEST(UnrolledListIterators, IteratorInvalidation) {
    unrolled_list<int> list;
    for (int i = 0; i < 5; ++i) {
        list.push_back(i);
    }
    
    auto it = list.begin();
    std::advance(it, 2);
    
    list.erase(it);
    
    std::vector<int> expected = {0, 1, 3, 4};
    EXPECT_THAT(list, ::testing::ElementsAreArray(expected));
}
