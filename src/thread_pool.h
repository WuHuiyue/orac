#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <future>
#include <functional>
#include <stdexcept>
#include <concepts>
#include <type_traits>

class ThreadPool {
public:
    explicit ThreadPool(size_t threads = std::thread::hardware_concurrency());
    ~ThreadPool();
    
    // 禁用拷贝和移动
    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;
    ThreadPool(ThreadPool&&) = delete;
    ThreadPool& operator=(ThreadPool&&) = delete;
    
    // 模板函数必须添加到头文件中
    // 添加任务到线程池
    template<typename F, typename... Args>
    requires std::invocable<F, Args...>
    auto enqueue(F&& f, Args&&... args) 
        -> std::future<std::invoke_result_t<F, Args...>> {
        
        using return_type = std::invoke_result_t<F, Args...>;
        
        auto task = std::packaged_task<return_type()>(
            std::bind(std::forward<F>(f), std::forward<Args>(args)...)
        );
        
        std::future<return_type> res = task.get_future();
        
        {
            std::scoped_lock lock(queue_mutex);
            if(stop) {
                throw std::runtime_error("enqueue on stopped ThreadPool");
            }
            tasks.emplace(std::move(task));
        }
        
        condition.notify_one();
        return res;
    }
    
    // 获取当前任务队列大小
    size_t task_count() const;
    
    // 获取线程池大小
    size_t pool_size() const;

private:
    std::vector<std::jthread> workers;  // C++20的jthread，自动join
    std::queue<std::packaged_task<void()>> tasks;
    
    mutable std::mutex queue_mutex;
    std::condition_variable condition;
    bool stop = false;
};