#pragma once

#include <iostream>
#include <chrono>

#include "../thread_pool.h"

class Test {
public:
    void run() {
        // 创建线程池，默认使用硬件并发数
        ThreadPool pool;
        
        // 添加任务
        auto task1 = pool.enqueue([] {
            std::this_thread::sleep_for(std::chrono::seconds(1));
            return 42;
        });
        
        auto task2 = pool.enqueue([](int x) {
            return x * x;
        }, 5);
        
        // 获取结果
        std::cout << "Task1 result: " << task1.get() << std::endl;
        std::cout << "Task2 result: " << task2.get() << std::endl;
        
        // 查看线程池状态
        std::cout << "Pool size: " << pool.pool_size() << std::endl;
        std::cout << "Pending tasks: " << pool.task_count() << std::endl;

    }
};