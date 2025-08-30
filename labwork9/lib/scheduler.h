#pragma once

#include <functional>
#include <unordered_map>
#include <vector>
#include <memory>
#include <stdexcept>

using TaskId = size_t;

class TTaskScheduler {
private:
    int taskCount = 0;

    class TaskBase {
    public:
        virtual ~TaskBase() = default;
        virtual void execute() = 0;
        virtual bool isExecuted() const = 0;
    };

    template <typename RetType, typename... Args>
    class Task : public TaskBase {
    private:
        std::function<RetType()> func;
        RetType result;
        bool executed = false;
    
    public:
        Task(std::function<RetType()> f) : func(std::move(f)) {}
        
        void execute() override {
            if (!executed) {
                result = func();
                executed = true;
            }
        }
        
        bool isExecuted() const override {
            return executed;
        }
        
        RetType getResult() {
            if (!executed) {
                execute();
            }
            return result;
        }
    };
    
    template <typename... Args>
    class Task<void, Args...> : public TaskBase {
    private:
        std::function<void()> func;
        bool executed = false;
    
    public:
        Task(std::function<void()> f) : func(std::move(f)) {}
        
        void execute() override {
            if (!executed) {
                func();
                executed = true;
            }
        }
        
        bool isExecuted() const override {
            return executed;
        }
        
        void getResult() {
            if (!executed) {
                execute();
            }
        }
    };
    
    template <typename T>
    class FutureResult {
    private:
        TTaskScheduler* scheduler;
        TaskId taskId;
        
    public:
        FutureResult(TTaskScheduler* s, TaskId id) : scheduler(s), taskId(id) {}
        
        operator T() {
            return scheduler->getResult<T>(taskId);
        }
        
        T get() {
            return scheduler->getResult<T>(taskId);
        }
        
        TaskId getTaskId() const {
            return taskId;
        }
    };

    std::unordered_map<TaskId, std::unique_ptr<TaskBase>> tasks;
    std::unordered_map<TaskId, std::vector<TaskId>> dependentTasks;
    std::unordered_map<TaskId, std::vector<TaskId>> dependencyTasks;
    TaskId nextTaskId = 0;

public:
    TTaskScheduler() = default;
    ~TTaskScheduler() = default;
    TTaskScheduler(const TTaskScheduler&) = delete;
    TTaskScheduler& operator=(const TTaskScheduler&) = delete;

    template <typename Func, typename... Args,
              typename = std::enable_if_t<(sizeof...(Args) <= 2), void>>
    TaskId add(Func&& func, Args&&... args) {
        TaskId taskId = nextTaskId++;
        
        auto taskFunc = [func = std::forward<Func>(func), 
                         args = std::make_tuple(std::forward<Args>(args)...),
                         this]() mutable {
            return std::apply(func, args);
        };
        
        using ReturnType = decltype(taskFunc());
        
        tasks[taskId] = std::make_unique<Task<ReturnType>>(std::move(taskFunc));
        
        checkDependencies(taskId, args...);
        
        return taskId;
    }
    
    template <typename RetType, typename ClassType, typename... MethodArgs, typename... TaskArgs,
              typename = std::enable_if_t<(sizeof...(TaskArgs) <= 2), void>>
    TaskId add(RetType (ClassType::*method)(MethodArgs...), ClassType& instance, TaskArgs&&... args) {
        auto taskFunc = [method, &instance, args = std::make_tuple(std::forward<TaskArgs>(args)...)]() mutable {
            return std::apply([&instance, method](auto&&... methodArgs) {
                return (instance.*method)(std::forward<decltype(methodArgs)>(methodArgs)...);
            }, args);
        };
        
        using ReturnType = RetType;
        
        TaskId taskId = nextTaskId++;
        tasks[taskId] = std::make_unique<Task<ReturnType>>(std::move(taskFunc));
        
        checkDependencies(taskId, args...);
        
        return taskId;
    }
    
    template <typename RetType, typename ClassType, typename... MethodArgs, typename... TaskArgs,
              typename = std::enable_if_t<(sizeof...(TaskArgs) <= 2), void>>
    TaskId add(RetType (ClassType::*method)(MethodArgs...) const, const ClassType& instance, TaskArgs&&... args) {
        auto taskFunc = [method, &instance, args = std::make_tuple(std::forward<TaskArgs>(args)...)]() mutable {
            return std::apply([&instance, method](auto&&... methodArgs) {
                return (instance.*method)(std::forward<decltype(methodArgs)>(methodArgs)...);
            }, args);
        };
        
        using ReturnType = RetType;
        
        TaskId taskId = nextTaskId++;
        tasks[taskId] = std::make_unique<Task<ReturnType>>(std::move(taskFunc));
        
        checkDependencies(taskId, args...);
        
        return taskId;
    }
    
    template <typename T>
    FutureResult<T> getFutureResult(TaskId id) {
        if (tasks.find(id) == tasks.end()) {
            throw std::runtime_error("Task not found");
        }
        
        return FutureResult<T>(this, id);
    }
    
    template <typename T>
    T getResult(TaskId id) {
        if (tasks.find(id) == tasks.end()) {
            throw std::runtime_error("Task not found");
        }
        
        if (!tasks[id]->isExecuted()) {
            executeTask(id);
        }
        
        auto* task = dynamic_cast<Task<T>*>(tasks[id].get());
        if (!task) {
            throw std::runtime_error("Task result type mismatch");
        }
        
        return task->getResult();
    }
    
    void executeAll() {
        for (const auto& [id, _] : tasks) {
            if (!tasks[id]->isExecuted()) {
                executeTask(id);
            }
        }
    }
    
private:
    void checkCyclicDependency(TaskId id) {
        std::vector<bool> visited(nextTaskId, false);
        std::vector<bool> recursionStack(nextTaskId, false);
        
        std::function<bool(TaskId)> isCyclic = [&](TaskId currentId) -> bool {
            if (!visited[currentId]) {
                visited[currentId] = true;
                recursionStack[currentId] = true;
                
                for (const auto& dependentId : dependencyTasks[currentId]) {
                    if (!visited[dependentId] && isCyclic(dependentId)) {
                        return true;
                    } else if (recursionStack[dependentId]) {
                        return true;
                    }
                }
            }
            recursionStack[currentId] = false;
            return false;
        };
        
        if (isCyclic(id)) {
            throw std::runtime_error("Cyclic dependency detected");
        }
    }
    
    void executeTask(TaskId id) {
        checkCyclicDependency(id);
        
        for (const auto& dependencyId : dependencyTasks[id]) {
            if (!tasks[dependencyId]->isExecuted()) {
                executeTask(dependencyId);
            }
        }
        
        tasks[id]->execute();
    }

    template<typename... Args>
    void checkDependencies(TaskId taskId, const Args&... args) {
    }

    template<typename T, typename... Rest>
    void checkDependencies(TaskId taskId, const FutureResult<T>& future, const Rest&... rest) {
        TaskId dependencyId = future.getTaskId();
        dependentTasks[dependencyId].push_back(taskId);
        dependencyTasks[taskId].push_back(dependencyId);
        
        checkDependencies(taskId, rest...);
    }

    template<typename Arg, typename... Rest>
    void checkDependencies(TaskId taskId, const Arg&, const Rest&... rest) {
        checkDependencies(taskId, rest...);
    }
};
