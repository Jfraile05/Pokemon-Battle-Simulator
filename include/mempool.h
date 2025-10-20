#ifndef MEMPOOL_H
#define MEMPOOL_H

#include <cstddef>
#include <vector>
#include <mutex>

// Simple fixed-block memory pool template
template<typename T>
class MemPool {
public:
    explicit MemPool(size_t blockSize = 1024) : blockSize_(blockSize) {
        allocateBlock();
    }

    ~MemPool() {
        for (void* p : blocks_) ::operator delete(p);
    }

    T* allocate() {
        std::lock_guard<std::mutex> lock(mu_);
        if (freeList_.empty()) allocateBlock();
        T* ptr = freeList_.back();
        freeList_.pop_back();
        return ptr;
    }

    void deallocate(T* obj) {
        std::lock_guard<std::mutex> lock(mu_);
        freeList_.push_back(obj);
    }

    template<typename... Args>
    T* create(Args&&... args) {
        T* p = allocate();
        return new (p) T(std::forward<Args>(args)...);
    }

    void destroy(T* p) {
        if (!p) return;
        p->~T();
        deallocate(p);
    }

private:
    void allocateBlock() {
        void* block = ::operator new(sizeof(T) * blockSize_);
        blocks_.push_back(block);
        T* base = static_cast<T*>(block);
        for (size_t i = 0; i < blockSize_; ++i)
            freeList_.push_back(&base[i]);
    }

    size_t blockSize_;
    std::vector<void*> blocks_;
    std::vector<T*> freeList_;
    std::mutex mu_;
};

#endif
