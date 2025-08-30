#include <unrolled_list.h>

#include <gtest/gtest.h>
#include <gmock/gmock.h>

TEST(UnrolledListElements, FrontBack) {
    unrolled_list<int> list;
    
    EXPECT_THROW(list.front(), std::out_of_range);
    EXPECT_THROW(list.back(), std::out_of_range);
    
    list.push_back(42);
    EXPECT_EQ(list.front(), 42);
    EXPECT_EQ(list.back(), 42);
    
    list.push_back(24);
    list.push_front(10);
    EXPECT_EQ(list.front(), 10);
    EXPECT_EQ(list.back(), 24);
}

TEST(UnrolledListElements, ConstFrontBack) {
    unrolled_list<int> mutableList;
    mutableList.push_back(10);
    mutableList.push_back(20);
    
    const unrolled_list<int>& list = mutableList;
    
    EXPECT_EQ(list.front(), 10);
    EXPECT_EQ(list.back(), 20);
}

TEST(UnrolledListElements, ModifyFrontBack) {
    unrolled_list<int> list;
    list.push_back(10);
    list.push_back(20);
    
    list.front() = 100;
    list.back() = 200;
    
    EXPECT_EQ(list.front(), 100);
    EXPECT_EQ(list.back(), 200);
    
    ASSERT_EQ(list.size(), 2);
    auto it = list.begin();
    EXPECT_EQ(*it, 100);
    ++it;
    EXPECT_EQ(*it, 200);
}

TEST(UnrolledListElements, PushOperations) {
    unrolled_list<int> list;
    
    int val1 = 10;
    list.push_back(val1);
    EXPECT_EQ(list.back(), 10);
    
    list.push_back(20);
    EXPECT_EQ(list.back(), 20);
    
    int val2 = 5;
    list.push_front(val2);
    EXPECT_EQ(list.front(), 5);
    
    list.push_front(0);
    EXPECT_EQ(list.front(), 0);
    
    std::vector<int> expected = {0, 5, 10, 20};
    
    auto list_it = list.begin();
    for (int val : expected) {
        EXPECT_EQ(*list_it++, val);
    }
}

TEST(UnrolledListElements, PopOperations) {
    unrolled_list<int> list;
    for (int i = 0; i < 5; ++i) {
        list.push_back(i);
    }
    
    EXPECT_EQ(list.size(), 5);
    
    list.pop_back();
    EXPECT_EQ(list.size(), 4);
    EXPECT_EQ(list.back(), 3);
    
    list.pop_front();
    EXPECT_EQ(list.size(), 3);
    EXPECT_EQ(list.front(), 1);
    
    std::vector<int> expected = {1, 2, 3};
    
    auto list_it = list.begin();
    for (int val : expected) {
        EXPECT_EQ(*list_it++, val);
    }
    
    unrolled_list<int> emptyList;
    EXPECT_NO_THROW(emptyList.pop_back());
    EXPECT_NO_THROW(emptyList.pop_front());
}

TEST(UnrolledListElements, InsertOperations) {
    unrolled_list<int> list;
    for (int i = 0; i < 5; ++i) {
        list.push_back(i * 10);
    }
    
    auto it = list.begin();
    it = list.insert(it, 5);
    EXPECT_EQ(*it, 5);
    
    it = list.begin();
    std::advance(it, 3);
    it = list.insert(it, 25);
    EXPECT_EQ(*it, 25);
    
    it = list.end();
    it = list.insert(it, 50);
    EXPECT_EQ(*it, 50);
    
    std::vector<int> expected = {5, 0, 10, 25, 20, 30, 40, 50};
    
    auto list_it = list.begin();
    for (int val : expected) {
        EXPECT_EQ(*list_it++, val);
    }
    
    it = list.begin();
    std::advance(it, 4);
    it = list.insert(it, 3, 15);
    EXPECT_EQ(*it, 15);
    
    expected = {5, 0, 10, 25, 15, 15, 15, 20, 30, 40, 50};
    
    list_it = list.begin();
    for (int val : expected) {
        EXPECT_EQ(*list_it++, val);
    }
}

TEST(UnrolledListElements, EraseOperations) {
    unrolled_list<int> list;
    for (int i = 0; i < 10; ++i) {
        list.push_back(i);
    }
    
    auto it = list.begin();
    it = list.erase(it);
    EXPECT_EQ(*it, 1);
    
    it = list.begin();
    std::advance(it, 3);
    it = list.erase(it);
    EXPECT_EQ(*it, 5);
    
    it = list.end();
    --it;
    it = list.erase(it);
    EXPECT_EQ(it, list.end());
    
    std::vector<int> expected = {1, 2, 3, 5, 6, 7, 8};
    
    auto list_it = list.begin();
    for (int val : expected) {
        EXPECT_EQ(*list_it++, val);
    }
    
    it = list.begin();
    auto it2 = it;
    std::advance(it2, 3);
    it = list.erase(it, it2);
    EXPECT_EQ(*it, 5);
    
    expected = {5, 6, 7, 8};
    
    list_it = list.begin();
    for (int val : expected) {
        EXPECT_EQ(*list_it++, val);
    }
}

TEST(UnrolledListElements, ClearOperation) {
    unrolled_list<int> list;
    for (int i = 0; i < 20; ++i) {
        list.push_back(i);
    }
    
    EXPECT_EQ(list.size(), 20);
    EXPECT_FALSE(list.empty());
    
    list.clear();
    
    EXPECT_EQ(list.size(), 0);
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.begin(), list.end());
    
    list.push_back(42);
    EXPECT_EQ(list.size(), 1);
    EXPECT_EQ(list.front(), 42);
}

TEST(UnrolledListElements, EmptyAndSize) {
    unrolled_list<int> list;
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0);
    
    list.push_back(1);
    EXPECT_FALSE(list.empty());
    EXPECT_EQ(list.size(), 1);
    
    list.clear();
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0);
}

TEST(UnrolledListElements, MaxSize) {
    unrolled_list<int> list;
    EXPECT_GT(list.max_size(), 0);
}

class ComplexType {
public:
    static inline int constructorCalls = 0;
    static inline int destructorCalls = 0;
    
    std::string data;
    
    ComplexType(const std::string& str) : data(str) {
        ++constructorCalls;
    }
    
    ComplexType(const ComplexType& other) : data(other.data) {
        ++constructorCalls;
    }
    
    ComplexType(ComplexType&& other) noexcept : data(std::move(other.data)) {
        ++constructorCalls;
    }
    
    ~ComplexType() {
        ++destructorCalls;
    }
    
    static void resetCounters() {
        constructorCalls = 0;
        destructorCalls = 0;
    }
};

TEST(UnrolledListElements, ComplexTypeHandling) {
    ComplexType::resetCounters();
    
    {
        unrolled_list<ComplexType> list;
        
        list.push_back(ComplexType("first"));
        list.push_back(ComplexType("second"));
        list.push_back(ComplexType("third"));
        
        EXPECT_EQ(list.size(), 3);
        EXPECT_EQ(list.front().data, "first");
        EXPECT_EQ(list.back().data, "third");
        
        auto it = list.begin();
        EXPECT_EQ(it->data, "first");
        ++it;
        EXPECT_EQ(it->data, "second");
        ++it;
        EXPECT_EQ(it->data, "third");
    }
    
    EXPECT_EQ(ComplexType::destructorCalls, ComplexType::constructorCalls);
}
