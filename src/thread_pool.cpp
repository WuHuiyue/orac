#include <iostream>

#include "thread_pool.h"

// 构造函数
ThreadPool::ThreadPool(size_t threads) : stop(false) {
    try {
        for(size_t i = 0; i < threads; ++i) {
            workers.emplace_back([this](std::stop_token st) {
                try {
                    while(true) {
                        std::packaged_task<void()> task;
                        
                        {
                            std::unique_lock lock(queue_mutex);
                            condition.wait(lock, [this, &st] {
                                return stop || !tasks.empty() || st.stop_requested();
                            });
                            
                            // 检查是否应该退出
                            if((stop || st.stop_requested()) && tasks.empty()) {
                                return;
                            }
                            
                            // 防御性检查
                            if(tasks.empty()) {
                                continue;
                            }
                            
                            task = std::move(tasks.front());
                            tasks.pop();
                        }
                        
                        // 在无锁状态下执行任务
                        task();
                    }
                } catch(const std::exception& e) {
                    std::cerr << "Worker thread error: " << e.what() << std::endl;
                }
            });
        }
    } catch(...) {
        stop = true;
        throw;
    }
}

// 获取任务数量
size_t ThreadPool::task_count() const {
    std::scoped_lock lock(queue_mutex);
    return tasks.size();
}

// 获取线程池大小
size_t ThreadPool::pool_size() const {
    return workers.size();
}

// 析构函数
ThreadPool::~ThreadPool() {
    {
        std::scoped_lock lock(queue_mutex);
        stop = true;
    }
    condition.notify_all();
}