#include <gtest/gtest.h>
#include "scheduler.h"
#include <cmath>

struct Calculator {
    int add(int a, int b) {
        return a + b;
    }
    
    float multiply(float a, float b) const {
        return a * b;
    }
    
    int value = 10;
};

TEST(SchedulerTest, BasicFunctions) {
    TTaskScheduler scheduler;
    
    auto id1 = scheduler.add([](int a, int b) { return a + b; }, 2, 3);
    EXPECT_EQ(scheduler.getResult<int>(id1), 5);
    
    auto id2 = scheduler.add([](int a) { return a * 2; }, 5);
    EXPECT_EQ(scheduler.getResult<int>(id2), 10);
    
    auto id3 = scheduler.add([]() { return 42; });
    EXPECT_EQ(scheduler.getResult<int>(id3), 42);
}

TEST(SchedulerTest, ClassMethods) {
    TTaskScheduler scheduler;
    Calculator calc;
    
    auto id1 = scheduler.add(&Calculator::add, calc, 5, 7);
    EXPECT_EQ(scheduler.getResult<int>(id1), 12);
    
    auto id2 = scheduler.add(&Calculator::multiply, calc, 2.5f, 3.0f);
    EXPECT_FLOAT_EQ(scheduler.getResult<float>(id2), 7.5f);
}

TEST(SchedulerTest, TaskDependencies) {
    TTaskScheduler scheduler;
    
    auto id1 = scheduler.add([](int a) { return a * 2; }, 5);
    auto id2 = scheduler.add([](int b) { return b + 3; }, scheduler.getFutureResult<int>(id1));
    auto id3 = scheduler.add([](int c) { return c * c; }, scheduler.getFutureResult<int>(id2));
    
    EXPECT_EQ(scheduler.getResult<int>(id3), 169);
}

TEST(SchedulerTest, CyclicDependencies) {
    TTaskScheduler scheduler;
    
    int value = 10;
    
    auto id1 = scheduler.add([value]() { return value; });
    auto future1 = scheduler.getFutureResult<int>(id1);
    
    auto id2 = scheduler.add([](int x) { return x + 5; }, future1);
    auto future2 = scheduler.getFutureResult<int>(id2);
    
    auto id3 = scheduler.add([](int y) { return y * 2; }, future2);
    auto future3 = scheduler.getFutureResult<int>(id3);
    
    EXPECT_NO_THROW(scheduler.getResult<int>(id3));
    
    TTaskScheduler schedulerWithCycle;
    
    EXPECT_EQ(scheduler.getResult<int>(id3), (value + 5) * 2);
}

TEST(SchedulerTest, ErrorHandling) {
    TTaskScheduler scheduler;
    
    EXPECT_THROW(scheduler.getResult<int>(999), std::runtime_error);
    EXPECT_THROW(scheduler.getFutureResult<int>(999), std::runtime_error);
    
    auto id = scheduler.add([]() { return 42; });
    
    EXPECT_THROW(scheduler.getResult<float>(id), std::runtime_error);
    
    EXPECT_NO_THROW(scheduler.getResult<int>(id));
    EXPECT_EQ(scheduler.getResult<int>(id), 42);
}

TEST(SchedulerTest, VoidFunctions) {
    TTaskScheduler scheduler;
    
    int value = 0;
    
    auto id1 = scheduler.add([&value]() -> void { value = 42; });
    
    auto id2 = scheduler.add([&value](int x) -> void { value += x; }, 10);
    
    auto id3 = scheduler.add([](int x) { return x * 2; }, 3);
    auto id4 = scheduler.add([&value](int x) -> void { value += x; }, 
                            scheduler.getFutureResult<int>(id3));
    
    scheduler.getResult<void>(id1); 
    scheduler.getResult<void>(id2);  
    int result3 = scheduler.getResult<int>(id3);  
    scheduler.getResult<void>(id4);  
    
    EXPECT_EQ(value, 58);
    
    EXPECT_NO_THROW(scheduler.getResult<void>(id1));
    EXPECT_NO_THROW(scheduler.getResult<void>(id2));
    EXPECT_NO_THROW(scheduler.getResult<void>(id4));
}

TEST(SchedulerTest, IndependentTasks) {
    TTaskScheduler scheduler;
    
    auto id1 = scheduler.add([](int a) { return a * 2; }, 10);
    auto id2 = scheduler.add([](int b) { return b + 5; }, 7);
    auto id3 = scheduler.add([](int c) { return c * c; }, 3);
    
    auto id4 = scheduler.add([](int x, int y) { return x + y; }, 
                            scheduler.getFutureResult<int>(id1), 
                            scheduler.getFutureResult<int>(id2));
    
    auto id5 = scheduler.add([](int z, int w) { return z * w; }, 
                            scheduler.getFutureResult<int>(id3), 
                            scheduler.getFutureResult<int>(id4));
    
    scheduler.executeAll();
    
    EXPECT_EQ(scheduler.getResult<int>(id1), 20);  
    EXPECT_EQ(scheduler.getResult<int>(id2), 12);  
    EXPECT_EQ(scheduler.getResult<int>(id3), 9);   
    EXPECT_EQ(scheduler.getResult<int>(id4), 32);  
    EXPECT_EQ(scheduler.getResult<int>(id5), 288);
}

TEST(SchedulerTest, ArgLimit) {
    TTaskScheduler scheduler;
    
    EXPECT_NO_THROW({
        scheduler.add([]() { return 1; });
        scheduler.add([](int a) { return a * 2; }, 5);
        scheduler.add([](int a, int b) { return a + b; }, 2, 3);
    });
        
    Calculator calc;
    EXPECT_NO_THROW({
        scheduler.add(&Calculator::add, calc, 1, 2);
    });
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
