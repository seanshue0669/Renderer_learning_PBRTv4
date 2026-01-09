#include "threadpool.h"

//Note: Constuctor & Destuctor
ThreadPool::ThreadPool(size_t p_threadCount){
    if(p_threadCount == 0){
        p_threadCount = std::thread::hardware_concurrency();
    }

    threads.reserve(p_threadCount);
    for(int i=0;i<p_threadCount;i++){
        threads.emplace_back([this]{ workerLoop(); });
    }    
}
ThreadPool::~ThreadPool(){
    {
        std::lock_guard<std::mutex> lock(mtx);
        stop = true;
    }

    cv.notify_all();

    for(auto& i_thread : threads){
        if(i_thread.joinable()) i_thread.join();
    }
    threads.clear();
}

void ThreadPool::workerLoop(){
    while (true) {
        std::function<void()> task;

        {
            std::unique_lock<std::mutex> lock(mtx);
            cv.wait(lock, [this] { return stop || !tasks.empty(); });
            //Note: Make sure all task has been finish
            if (stop && tasks.empty()) {
                return; 
            }
            //Note: Update the queue
            task = std::move(tasks.front());
            tasks.pop();
        }
        //Note: Run task
        task();         
    }
}
