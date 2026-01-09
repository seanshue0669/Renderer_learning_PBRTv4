#ifndef THREADPOOL_H
#define THREADPOOL_H

#include <vector>
#include <thread>
#include <future>
#include <queue>
#include <type_traits>
#include <functional>
#include <mutex>
#include <condition_variable>
#include <memory>

class ThreadPool{
    public:
        ThreadPool(size_t p_threadCount);
        ~ThreadPool();
        
        //Note: Push task into the 
        template<class F,class ...Args>
        auto submit(F&& f, Args&&... args)
            -> std::future<std::decay_t<std::invoke_result_t<F, Args...>>>{
            #pragma region Imp of submit
            //Note: The return type of the task
            using return_t = std::decay_t<std::invoke_result_t<F, Args...>>;

            //Note: A Zero-arg callable-stores f+args, delayed call, handles void return    
            auto invoker = [fn = std::forward<F>(f),
                        tup = std::make_tuple(std::forward<Args>(args)...)]() 
                        mutable -> return_t 
            {
                if constexpr (std::is_void_v<return_t>) {
                    std::apply(std::move(fn), std::move(tup));
                        return; // void 
                    } 
                else return std::apply(std::move(fn), std::move(tup)); // other case
            };

            //Note: Encapsulate into smt_ptr (ensure able to copy and release properly)
            auto task = std::make_shared<std::packaged_task<return_t()>>(std::move(invoker));
            
            //Note: Get the future before push into queue    
            std::future<return_t> fut = task->get_future();
            
            //Note: Push into queue
            {
                std::lock_guard<std::mutex> lock(mtx);
                tasks.emplace([task]{ (*task)(); });
            }
            cv.notify_one();
            return fut;
            #pragma endregion
        }
    private:
        bool stop = false;
        //Note: Lock for tasks queue]
        std::mutex              mtx;
        //Note: Notify workers (new task or stop)
        std::condition_variable cv;
        
        //Note: Container for thread and task
        std::queue<std::function<void()>> tasks;
        std::vector<std::thread>          threads;

        //Note: Loop of the thread
        void workerLoop();
};

#endif