#pragma once

#include <cstdint>
#include <iostream>
#include <mutex>
#include <optional>
#include <queue>
#include <cstddef>
#include <semaphore>

// Thread safe 

template <class T>
class WorkQueue {
public:
    static constexpr std::ptrdiff_t kMaxPending = 65536;

    // Call only after the SQLite transaction for this ID has committed.
    void enqueue(T data) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            queue_.push(data);
        }
        sem_.release();
    }

    // Push a sentinel value so the worker exits cleanly after prior items.
    void stop() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            queue_.push(std::nullopt);
        }
        sem_.release();
    }

    // Blocks until an item or sentinel is available.
    std::optional<T> pop() {
        sem_.acquire();
        std::lock_guard<std::mutex> lock(mutex_);
        auto item = queue_.front();
        queue_.pop();
        return item;
    }

private:
    std::mutex mutex_;
    std::queue<std::optional<T>> queue_;
    std::counting_semaphore<kMaxPending> sem_{0};
};