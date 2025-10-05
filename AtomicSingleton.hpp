#pragma once
#include <iostream>
#include <mutex>
#include <atomic>

class AtomicSingleton {
private:
    static std::atomic<AtomicSingleton*> instance;
    static std::mutex mtx;
    int value;

    // Private constructor
    AtomicSingleton() : value(0) {
        std::cout << "Atomic Singleton instance is created.\n";
    }

public:
    // Delete copy and assignment
    AtomicSingleton(const AtomicSingleton&) = delete;
    AtomicSingleton& operator=(const AtomicSingleton&) = delete;

    // Thread-safe lazy initialization using double-checked locking
    static AtomicSingleton* getInstance() {
        AtomicSingleton* tmp = instance.load(std::memory_order_acquire);
        if (tmp == nullptr) {
            std::lock_guard<std::mutex> lock(mtx);
            tmp = instance.load(std::memory_order_relaxed);
            if (tmp == nullptr) {
                tmp = new AtomicSingleton();
                instance.store(tmp, std::memory_order_release);
            }
        }
        return tmp;
    }

    // Regular (non-static) methods
    void setValue(int v) {
        value = v;
    }

    int getValue() const {
        return value;
    }
};

// Static member definitions
std::atomic<AtomicSingleton*> AtomicSingleton::instance{nullptr};
std::mutex AtomicSingleton::mtx;
