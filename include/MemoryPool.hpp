#pragma once
#include <array>
#include <stack>
#include <cstddef>
#include <new>
#include <stdexcept>

template <typename T, std::size_t Capacity>
class MemoryPool {
public:
    MemoryPool() {
        for (std::size_t i = 0; i < Capacity; ++i)
            m_free.push(reinterpret_cast<T*>(&m_storage[i]));
    }

    template <typename... Args>
    T* construct(Args&&... args) {
        if (m_free.empty()) throw std::bad_alloc();
        T* ptr = m_free.top();
        m_free.pop();
        return new (ptr) T(std::forward<Args>(args)...);
    }

    void destroy(T* ptr) {
        ptr->~T();
        m_free.push(ptr);
    }

    std::size_t available() const { return m_free.size(); }

private:
    using Storage = std::aligned_storage_t<sizeof(T), alignof(T)>;
    std::array<Storage, Capacity> m_storage;
    std::stack<T*> m_free;
};
